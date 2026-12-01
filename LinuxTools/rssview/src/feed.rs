use anyhow::Result;
use std::time::{SystemTime, UNIX_EPOCH};

#[derive(Debug, Clone)]
pub struct FetchedFeed {
    pub title: String,
    pub site_url: String,
    pub entries: Vec<FetchedEntry>,
    pub etag: Option<String>,
    pub last_modified: Option<String>,
}

#[derive(Debug, Clone)]
pub struct FetchedEntry {
    pub guid: String,
    pub title: String,
    pub link: String,
    pub author: String,
    pub summary_html: String,
    pub content_html: String,
    pub published_at: Option<String>,
}

pub fn now_rfc3339() -> String {
    let secs = SystemTime::now()
        .duration_since(UNIX_EPOCH)
        .map(|d| d.as_secs() as i64)
        .unwrap_or(0);
    format_timestamp(secs)
}

fn format_timestamp(secs: i64) -> String {
    // Minimal RFC3339 UTC formatter (avoid chrono dep).
    let days = secs / 86400;
    let rem = secs % 86400;
    let (h, m, s) = (rem / 3600, (rem % 3600) / 60, rem % 60);
    let (y, mo, d) = civil_from_days(days);
    format!("{y:04}-{mo:02}-{d:02}T{h:02}:{m:02}:{s:02}Z")
}

/// Howard Hinnant's days->civil
fn civil_from_days(z: i64) -> (i64, u32, u32) {
    let z = z + 719468;
    let era = if z >= 0 { z } else { z - 146096 } / 146097;
    let doe = (z - era * 146097) as u64; // [0, 146096]
    let yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    let y = yoe as i64 + era * 400;
    let doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    let mp = (5 * doy + 2) / 153;
    let d = (doy - (153 * mp + 2) / 5 + 1) as u32;
    let m = if mp < 10 { mp + 3 } else { mp - 9 } as u32;
    (if m <= 2 { y + 1 } else { y }, m, d)
}

pub fn fetch_feed(
    url: &str,
    etag: Option<&str>,
    last_modified: Option<&str>,
) -> Result<Option<FetchedFeed>> {
    let mut req = ureq::get(url).header("User-Agent", "rssview/0.1");
    if let Some(e) = etag {
        req = req.header("If-None-Match", e);
    }
    if let Some(lm) = last_modified {
        req = req.header("If-Modified-Since", lm);
    }
    let resp = match req.call() {
        Ok(r) => r,
        Err(ureq::Error::StatusCode(304)) => return Ok(None),
        Err(e) => return Err(e.into()),
    };
    // ureq returns Ok for 304 (not a 4xx/5xx); treat as unchanged.
    if resp.status() == 304 {
        return Ok(None);
    }
    let new_etag = resp
        .headers()
        .get("etag")
        .and_then(|v| v.to_str().ok())
        .map(|s| s.to_string());
    let new_lm = resp
        .headers()
        .get("last-modified")
        .and_then(|v| v.to_str().ok())
        .map(|s| s.to_string());
    let body = resp.into_body().read_to_string()?;
    if body.trim().is_empty() {
        anyhow::bail!("empty feed body");
    }
    let feed = parse_feed(&body)?;
    Ok(Some(FetchedFeed {
        title: feed.title,
        site_url: feed.site_url,
        entries: feed.entries,
        etag: new_etag,
        last_modified: new_lm,
    }))
}

pub fn parse_feed(xml: &str) -> Result<FetchedFeed> {
    let parsed = feed_rs::parser::parse(xml.as_bytes())?;
    let title = parsed.title.map(|t| t.content).unwrap_or_default();
    let site_url = parsed
        .links
        .iter()
        .find(|l| {
            l.rel.as_deref() == Some("alternate")
                || l.rel.as_deref().is_none()
                || l.rel.as_deref() == Some("")
        })
        .or_else(|| parsed.links.first())
        .map(|l| l.href.clone())
        .unwrap_or_default();

    let mut entries = Vec::new();
    for e in parsed.entries {
        let guid = if !e.id.is_empty() {
            e.id.clone()
        } else {
            e.links
                .first()
                .map(|l| l.href.clone())
                .unwrap_or_else(|| {
                    format!(
                        "{}|{}",
                        e.title.as_ref().map(|t| t.content.clone()).unwrap_or_default(),
                        e.published
                            .map(|d| d.to_rfc3339())
                            .or_else(|| e.updated.map(|d| d.to_rfc3339()))
                            .unwrap_or_default()
                    )
                })
        };

        let link = e
            .links
            .iter()
            .find(|l| l.rel.as_deref() != Some("replies") && l.rel.as_deref() != Some("self"))
            .or_else(|| e.links.first())
            .map(|l| l.href.clone())
            .unwrap_or_default();

        let author = e
            .authors
            .first()
            .map(|a| a.name.clone())
            .unwrap_or_default();

        let content_html = e
            .content
            .and_then(|c| c.body)
            .unwrap_or_default();
        let summary_html = e.summary.map(|s| s.content).unwrap_or_default();

        let published_at = e
            .published
            .map(|d| d.to_rfc3339())
            .or_else(|| e.updated.map(|d| d.to_rfc3339()));

        entries.push(FetchedEntry {
            guid,
            title: e.title.map(|t| t.content).unwrap_or_default(),
            link,
            author,
            summary_html,
            content_html,
            published_at,
        });
    }

    Ok(FetchedFeed {
        title,
        site_url,
        entries,
        etag: None,
        last_modified: None,
    })
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn parse_rss2_sample() {
        let xml = r#"<?xml version="1.0"?>
        <rss version="2.0"><channel>
          <title>Sample</title>
          <link>https://example.com</link>
          <item>
            <title>Hello</title>
            <link>https://example.com/1</link>
            <guid>https://example.com/1</guid>
            <description>&lt;p&gt;A &amp; B&lt;/p&gt;</description>
            <pubDate>Mon, 01 Jan 2024 00:00:00 GMT</pubDate>
          </item>
        </channel></rss>"#;
        let f = parse_feed(xml).unwrap();
        assert_eq!(f.title, "Sample");
        assert_eq!(f.entries.len(), 1);
        assert_eq!(f.entries[0].title, "Hello");
        assert_eq!(f.entries[0].link, "https://example.com/1");
    }

    #[test]
    fn parse_atom_sample() {
        let xml = r#"<?xml version="1.0"?>
        <feed xmlns="http://www.w3.org/2005/Atom">
          <title>Atom Feed</title>
          <link href="https://example.com/"/>
          <entry>
            <title>Entry</title>
            <id>urn:1</id>
            <link href="https://example.com/e1"/>
            <updated>2024-01-02T00:00:00Z</updated>
            <content type="html">&lt;p&gt;body&lt;/p&gt;</content>
          </entry>
        </feed>"#;
        let f = parse_feed(xml).unwrap();
        assert_eq!(f.title, "Atom Feed");
        assert_eq!(f.entries.len(), 1);
        assert_eq!(f.entries[0].guid, "urn:1");
    }

    #[test]
    fn parse_cjk_content() {
        let xml = r#"<?xml version="1.0"?>
        <rss version="2.0"><channel>
          <title>中文源</title>
          <item><title>中文标题</title><description>内容</description></item>
        </channel></rss>"#;
        let f = parse_feed(xml).unwrap();
        assert_eq!(f.title, "中文源");
        assert_eq!(f.entries[0].title, "中文标题");
    }
}
