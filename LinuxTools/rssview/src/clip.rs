//! Obsidian blockquote + footnote clip writer.

use anyhow::{Context, Result};
use std::fs;
use std::path::Path;

/// Find next numeric footnote id for a file (1 if empty).
pub fn next_footnote_id(text: &str) -> u32 {
    let mut max = 0u32;
    for line in text.lines() {
        // definition: [^N]:
        if let Some(rest) = line.trim_start().strip_prefix("[^") {
            if let Some(end) = rest.find(']') {
                let label = &rest[..end];
                if let Ok(n) = label.parse::<u32>() {
                    if rest[end..].starts_with("]:") || line.trim_start().starts_with(&format!("[^{label}]:")) {
                        max = max.max(n);
                    }
                }
            }
        }
        // reference: [^N]
        let mut idx = 0;
        let bytes = line.as_bytes();
        while idx < line.len() {
            if bytes[idx] == b'[' && line[idx..].starts_with("[^") {
                if let Some(end) = line[idx..].find(']') {
                    let label = &line[idx + 2..idx + end];
                    if let Ok(n) = label.parse::<u32>() {
                        max = max.max(n);
                    }
                    idx += end + 1;
                    continue;
                }
            }
            idx += 1;
        }
    }
    max + 1
}

/// Render a clip block (blockquote + attribution + footnote def).
pub fn render_clip(text: &str, title: &str, url: &str, id: u32) -> String {
    let mut quote = String::new();
    for line in text.lines() {
        if line.is_empty() {
            quote.push_str("> \n");
        } else {
            quote.push_str("> ");
            quote.push_str(line);
            quote.push('\n');
        }
    }
    // trim trailing blank quote line
    while quote.ends_with("> \n") {
        quote.truncate(quote.len() - 3);
    }
    if !quote.is_empty() && !quote.ends_with('\n') {
        quote.push('\n');
    }
    let title = sanitize_title(title);
    format!(
        "{quote}> \n> — {title} [^{id}]\n\n[^{id}]: {url}\n"
    )
}

fn sanitize_title(title: &str) -> String {
    title
        .replace('[', "［")
        .replace(']', "］")
        .replace('\n', " ")
        .trim()
        .to_string()
}

/// Append a clip to the target note, allocating a footnote id.
pub fn append_clip(path: &Path, text: &str, title: &str, url: &str) -> Result<u32> {
    if let Some(parent) = path.parent() {
        fs::create_dir_all(parent)
            .with_context(|| format!("create {}", parent.display()))?;
    }
    let existing = if path.exists() {
        fs::read_to_string(path).with_context(|| format!("read {}", path.display()))?
    } else {
        String::new()
    };
    let id = next_footnote_id(&existing);
    let block = render_clip(text, title, url, id);

    let mut out = existing;
    if !out.is_empty() {
        if !out.ends_with('\n') {
            out.push('\n');
        }
        if !out.ends_with("\n\n") {
            out.push('\n');
        }
    }
    out.push_str(&block);

    // atomic-ish write
    let tmp = path.with_extension("md.tmp");
    fs::write(&tmp, &out).with_context(|| format!("write {}", tmp.display()))?;
    fs::rename(&tmp, path).with_context(|| format!("rename {}", path.display()))?;
    Ok(id)
}

/// Enumerate vault markdown notes (relative paths, no extension).
pub fn list_notes(vault: &Path) -> Result<Vec<String>> {
    let mut out = Vec::new();
    walk(vault, vault, &mut out)?;
    out.sort();
    Ok(out)
}

fn walk(root: &Path, dir: &Path, out: &mut Vec<String>) -> Result<()> {
    if !dir.is_dir() {
        return Ok(());
    }
    for entry in fs::read_dir(dir).with_context(|| format!("read_dir {}", dir.display()))? {
        let entry = entry?;
        let path = entry.path();
        let name = entry.file_name().to_string_lossy().to_string();
        if path.is_dir() {
            if name == ".obsidian" || name == ".git" || name.starts_with('.') {
                continue;
            }
            walk(root, &path, out)?;
        } else if name.ends_with(".md") {
            if let Ok(rel) = path.strip_prefix(root) {
                let rel = rel.to_string_lossy().replace('\\', "/");
                let rel = rel.trim_end_matches(".md").to_string();
                out.push(rel);
            }
        }
    }
    Ok(())
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn footnote_empty() {
        assert_eq!(next_footnote_id(""), 1);
        assert_eq!(next_footnote_id("hello"), 1);
    }

    #[test]
    fn footnote_existing() {
        assert_eq!(next_footnote_id("text [^1]\n\n[^1]: url"), 2);
        assert_eq!(next_footnote_id("[^3]: only def"), 4);
        assert_eq!(next_footnote_id("[^abc]: named\n[^2]: num"), 3);
    }

    #[test]
    fn footnote_ref_only() {
        assert_eq!(next_footnote_id("see [^5] here"), 6);
    }

    #[test]
    fn render_golden() {
        let out = render_clip("hello\nworld", "My Title", "https://x.com/a", 1);
        assert_eq!(
            out,
            "> hello\n> world\n> \n> — My Title [^1]\n\n[^1]: https://x.com/a\n"
        );
    }

    #[test]
    fn title_brackets_escaped() {
        let out = render_clip("t", "a [b] c", "u", 1);
        assert!(out.contains("a ［b］ c"), "got: {out}");
    }

    #[test]
    fn append_allocates() {
        let dir = std::env::temp_dir().join("rssview-clip-test");
        let _ = fs::remove_dir_all(&dir);
        fs::create_dir_all(&dir).unwrap();
        let path = dir.join("note.md");
        let id1 = append_clip(&path, "one", "T", "https://a").unwrap();
        let id2 = append_clip(&path, "two", "T", "https://b").unwrap();
        assert_eq!(id1, 1);
        assert_eq!(id2, 2);
        let text = fs::read_to_string(&path).unwrap();
        assert!(text.contains("[^1]: https://a"));
        assert!(text.contains("[^2]: https://b"));
    }
}

#[cfg(test)]
mod e2e_clip {
    use super::*;
    use std::fs;

    #[test]
    fn append_twice_with_collision() {
        let dir = std::env::temp_dir().join("rssview-e2e-vault");
        let _ = fs::remove_dir_all(&dir);
        fs::create_dir_all(&dir).unwrap();
        let path = dir.join("RSS-Inbox.md");
        // pre-seed a footnote to force collision handling
        fs::write(&path, "existing [^1]\n\n[^1]: https://old.example\n").unwrap();
        let id = append_clip(&path, "第一段摘录\n第二行", "标题甲", "https://a.example/1").unwrap();
        assert_eq!(id, 2, "should allocate [^2] when [^1] exists");
        let id2 = append_clip(&path, "另一段", "标题乙", "https://b.example/2").unwrap();
        assert_eq!(id2, 3);
        let out = fs::read_to_string(&path).unwrap();
        assert!(out.contains("> 第一段摘录"));
        assert!(out.contains("> — 标题甲 [^2]"));
        assert!(out.contains("[^2]: https://a.example/1"));
        assert!(out.contains("> — 标题乙 [^3]"));
    }
}
