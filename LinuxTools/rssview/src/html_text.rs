//! HTML → plain text for the reading pane.
//! Preprocess links to `text (url)`, then nanohtml2text.

/// Convert article HTML into readable plain text.
pub fn html_to_display(html: &str) -> String {
    if html.trim().is_empty() {
        return String::new();
    }
    let rewritten = rewrite_links(html);
    let text = nanohtml2text::html2text(&rewritten);
    normalize(&text)
}

/// `<a href="URL">TEXT</a>` → `TEXT (URL)`
/// `<img alt="ALT">` → `[图: ALT]`
fn rewrite_links(html: &str) -> String {
    let mut out = String::with_capacity(html.len());
    let bytes = html.as_bytes();
    let mut i = 0;
    let lower = html.to_ascii_lowercase();

    while i < bytes.len() {
        if bytes[i] == b'<' && lower[i..].starts_with("<a ") {
            if let Some(end) = find_tag_end(html, i) {
                let tag = &html[i..=end];
                let href = attr_value(tag, "href").unwrap_or_default();
                // find matching </a>
                let close = find_closing_a(html, end + 1);
                let inner = &html[end + 1..close];
                let text = strip_tags(inner);
                let text = decode_entities(&text);
                if href.is_empty() {
                    out.push_str(&text);
                } else {
                    out.push_str(&text);
                    out.push_str(" (");
                    out.push_str(&decode_entities(&href));
                    out.push(')');
                }
                // skip past </a> if present
                let mut j = close;
                let rest = &lower[j..];
                if rest.starts_with("</a>") {
                    j += 4;
                }
                i = j;
                continue;
            }
        }
        if bytes[i] == b'<' && (lower[i..].starts_with("<img")) {
            if let Some(end) = find_tag_end(html, i) {
                let tag = &html[i..=end];
                let alt = attr_value(tag, "alt").unwrap_or_default();
                out.push_str("[图: ");
                out.push_str(&decode_entities(&alt));
                out.push(']');
                i = end + 1;
                continue;
            }
        }
        out.push(bytes[i] as char); // may break UTF-8 for multi-byte; fix below
        i += 1;
    }
    // The byte-wise push above can corrupt UTF-8. Do a char-safe pass instead if needed.
    // Safer: rebuild with char_indices — rewrite properly:
    rewrite_links_char_safe(html)
}

fn rewrite_links_char_safe(html: &str) -> String {
    let mut out = String::with_capacity(html.len());
    let lower = html.to_ascii_lowercase();
    let mut i = 0;
    let chars: Vec<(usize, char)> = html.char_indices().collect();

    // Work on byte indices via char_indices positions
    while i < html.len() {
        if lower[i..].starts_with("<a ") {
            if let Some(end) = find_tag_end(html, i) {
                let tag = &html[i..=end];
                let href = attr_value(tag, "href").unwrap_or_default();
                let close = find_closing_a(html, end + 1);
                let inner = &html[end + 1..close];
                let text = decode_entities(&strip_tags(inner));
                if href.is_empty() {
                    out.push_str(&text);
                } else {
                    out.push_str(&text);
                    out.push_str(" (");
                    out.push_str(&decode_entities(&href));
                    out.push(')');
                }
                let mut j = close;
                if lower[j..].starts_with("</a>") {
                    j += 4;
                }
                i = j;
                continue;
            }
        }
        if lower[i..].starts_with("<img") {
            if let Some(end) = find_tag_end(html, i) {
                let tag = &html[i..=end];
                let alt = attr_value(tag, "alt").unwrap_or_default();
                out.push_str("[图: ");
                out.push_str(&decode_entities(&alt));
                out.push(']');
                i = end + 1;
                continue;
            }
        }
        // copy one char
        let ch = html[i..].chars().next().unwrap();
        out.push(ch);
        i += ch.len_utf8();
    }
    let _ = chars;
    out
}

fn find_tag_end(s: &str, start: usize) -> Option<usize> {
    s[start..].find('>').map(|p| start + p)
}

fn find_closing_a(s: &str, from: usize) -> usize {
    let lower = s.to_ascii_lowercase();
    let mut depth = 1;
    let mut i = from;
    while i < lower.len() {
        if lower[i..].starts_with("<a ") {
            depth += 1;
            i += 3;
            continue;
        }
        if lower[i..].starts_with("</a>") {
            depth -= 1;
            if depth == 0 {
                return i;
            }
            i += 4;
            continue;
        }
        i += 1;
    }
    s.len()
}

fn attr_value(tag: &str, name: &str) -> Option<String> {
    let lower = tag.to_ascii_lowercase();
    let pat = format!("{name}=");
    let mut idx = 0;
    while let Some(p) = lower[idx..].find(&pat) {
        let at = idx + p;
        // must be preceded by whitespace or start
        if at > 0 {
            let prev = tag[..at].chars().next_back();
            if prev.map(|c| !c.is_whitespace() && c != '"').unwrap_or(false) {
                // could be data-attr= e.g. data-href= — check
                let before = &lower[..at];
                if before.ends_with('-') || before.ends_with(':') {
                    idx = at + pat.len();
                    continue;
                }
            }
        }
        let mut j = at + pat.len();
        let b = tag.as_bytes();
        if j < b.len() && (b[j] == b'"' || b[j] == b'\'') {
            let quote = b[j] as char;
            j += 1;
            let start = j;
            while j < b.len() && tag.as_bytes()[j] != quote as u8 {
                j += 1;
            }
            return Some(tag[start..j].to_string());
        } else {
            let start = j;
            while j < b.len() && !tag.as_bytes()[j].is_ascii_whitespace() && b[j] != b'>' {
                j += 1;
            }
            return Some(tag[start..j].to_string());
        }
    }
    None
}

fn strip_tags(html: &str) -> String {
    let mut out = String::new();
    let mut in_tag = false;
    for c in html.chars() {
        match c {
            '<' => in_tag = true,
            '>' => in_tag = false,
            _ if !in_tag => out.push(c),
            _ => {}
        }
    }
    out
}

pub fn decode_entities(s: &str) -> String {
    let mut out = String::with_capacity(s.len());
    let mut i = 0;
    while i < s.len() {
        if s[i..].starts_with("&amp;") {
            out.push('&');
            i += 5;
        } else if s[i..].starts_with("&lt;") {
            out.push('<');
            i += 4;
        } else if s[i..].starts_with("&gt;") {
            out.push('>');
            i += 4;
        } else if s[i..].starts_with("&quot;") {
            out.push('"');
            i += 6;
        } else if s[i..].starts_with("&nbsp;") {
            out.push(' ');
            i += 6;
        } else if s[i..].starts_with("&#39;") || s[i..].starts_with("&apos;") {
            out.push('\'');
            i += if s[i..].starts_with("&#39;") { 5 } else { 6 };
        } else if s[i..].starts_with("&#") {
            // numeric
            let rest = &s[i + 2..];
            let end = rest.find(';').unwrap_or(0);
            if let Ok(n) = rest[..end].parse::<u32>() {
                if let Some(c) = char::from_u32(n) {
                    out.push(c);
                }
                i += 2 + end + 1;
                continue;
            }
            out.push('&');
            i += 1;
        } else {
            let c = s[i..].chars().next().unwrap();
            out.push(c);
            i += c.len_utf8();
        }
    }
    out
}

fn normalize(text: &str) -> String {
    // Unescape remaining entities that nanohtml2text may leave, collapse blank lines.
    let text = decode_entities(text);
    let mut out = String::with_capacity(text.len());
    let mut blank = 0;
    for line in text.lines() {
        let t = line.trim_end();
        if t.is_empty() {
            blank += 1;
            if blank <= 1 {
                out.push('\n');
            }
        } else {
            blank = 0;
            out.push_str(t);
            out.push('\n');
        }
    }
    out.trim().to_string()
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn link_rewrite() {
        let html = r#"<p>Hello <a href="https://x.com">world</a>!</p>"#;
        let out = html_to_display(html);
        assert!(out.contains("world (https://x.com)"), "got: {out}");
    }

    #[test]
    fn paragraphs() {
        let html = "<p>one</p><p>two</p>";
        let out = html_to_display(html);
        assert!(out.contains("one"));
        assert!(out.contains("two"));
    }

    #[test]
    fn img_alt() {
        let out = html_to_display(r#"<img alt="cat" src="x.png">"#);
        assert!(out.contains("[图: cat]"), "got: {out}");
    }

    #[test]
    fn entities() {
        let out = html_to_display("<p>a &amp; b &lt;c&gt;</p>");
        assert!(out.contains("a & b <c>"), "got: {out}");
    }

    #[test]
    fn nested_a_rejected_safely() {
        let out = html_to_display(r#"<a href="u1">x <a href="u2">y</a></a>"#);
        assert!(out.contains("x"), "got: {out}");
    }
}
