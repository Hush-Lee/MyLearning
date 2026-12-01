//! Minimal OPML import: extract `outline` nodes with `xmlUrl`.

use anyhow::{Context, Result};
use quick_xml::events::Event;
use quick_xml::reader::Reader;
use std::path::Path;

/// Returns (title, feed_url) pairs.
pub fn parse_opml(path: &Path) -> Result<Vec<(String, String)>> {
    let text = std::fs::read_to_string(path)
        .with_context(|| format!("read {}", path.display()))?;
    parse_opml_str(&text)
}

pub fn parse_opml_str(text: &str) -> Result<Vec<(String, String)>> {
    let mut reader = Reader::from_str(text);
    reader.config_mut().trim_text(true);
    let mut out = Vec::new();
    let mut buf = Vec::new();
    loop {
        match reader.read_event_into(&mut buf) {
            Ok(Event::Empty(ref e)) | Ok(Event::Start(ref e)) => {
                let name = String::from_utf8_lossy(e.name().as_ref()).to_string();
                if name.eq_ignore_ascii_case("outline") {
                    let mut xml_url = String::new();
                    let mut title = String::new();
                    for attr in e.attributes().flatten() {
                        let key = String::from_utf8_lossy(attr.key.as_ref()).to_string();
                        let val = attr
                            .unescape_value()
                            .map(|v| v.to_string())
                            .unwrap_or_default();
                        if key.eq_ignore_ascii_case("xmlUrl") {
                            xml_url = val;
                        } else if key.eq_ignore_ascii_case("text") && title.is_empty() {
                            title = val.clone();
                        } else if key.eq_ignore_ascii_case("title") && title.is_empty() {
                            title = val;
                        }
                    }
                    if !xml_url.is_empty() {
                        if title.is_empty() {
                            title = xml_url.clone();
                        }
                        out.push((title, xml_url));
                    }
                    // folders without xmlUrl are skipped (their children are separate events)
                }
            }
            Ok(Event::Eof) => break,
            Ok(_) => {}
            Err(e) => anyhow::bail!("OPML parse error: {e}"),
        }
        buf.clear();
    }
    Ok(out)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn basic_opml() {
        let xml = r#"<?xml version="1.0"?>
        <opml version="2.0">
          <body>
            <outline text="News" title="News">
              <outline text="BBC" title="BBC" type="rss" xmlUrl="https://feeds.bbci.co.uk/news/rss.xml" htmlUrl="https://www.bbc.com"/>
              <outline text="Rust" type="rss" xmlUrl="https://blog.rust-lang.org/feed.xml"/>
            </outline>
            <outline text="Solo" xmlUrl="https://example.com/feed"/>
          </body>
        </opml>"#;
        let feeds = parse_opml_str(xml).unwrap();
        assert_eq!(feeds.len(), 3);
        assert_eq!(feeds[0].0, "BBC");
        assert_eq!(feeds[0].1, "https://feeds.bbci.co.uk/news/rss.xml");
        assert_eq!(feeds[1].0, "Rust");
        assert_eq!(feeds[2].1, "https://example.com/feed");
    }

    #[test]
    fn folder_without_url_skipped() {
        let xml = r#"<opml><body>
          <outline text="Folder">
            <outline text="Child" xmlUrl="https://c.example/f"/>
          </outline>
        </body></opml>"#;
        let feeds = parse_opml_str(xml).unwrap();
        assert_eq!(feeds.len(), 1);
        assert_eq!(feeds[0].0, "Child");
    }

    #[test]
    fn title_fallback_to_url() {
        let xml = r#"<opml><body>
          <outline xmlUrl="https://x.example/rss"/>
        </body></opml>"#;
        let feeds = parse_opml_str(xml).unwrap();
        assert_eq!(feeds[0].0, "https://x.example/rss");
    }
}
