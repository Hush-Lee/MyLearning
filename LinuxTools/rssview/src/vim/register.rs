use super::buffer::{Pos, VimBuf};

/// Put register content after (or before) cursor.
pub fn put(buf: &mut VimBuf, before: bool) {
    if buf.readonly {
        return;
    }
    buf.push_undo();
    let text = buf.register.clone();
    let linewise = buf.linewise_register;
    if text.is_empty() {
        return;
    }
    if linewise {
        let lines: Vec<Vec<char>> = text.lines().map(|l| l.chars().collect()).collect();
        let at = if before {
            buf.cursor.line
        } else {
            buf.cursor.line + 1
        };
        let at = at.min(buf.lines.len());
        for (i, l) in lines.into_iter().enumerate() {
            buf.lines.insert(at + i, l);
        }
        buf.cursor.line = at;
        buf.cursor.col = 0;
        buf.clamp_cursor();
    } else {
        let parts: Vec<String> = text.split('\n').map(|s| s.to_string()).collect();
        let (line, col) = (buf.cursor.line, buf.cursor.col);
        let line_len = buf.line_len(line);
        if parts.len() == 1 {
            let chars: Vec<char> = parts[0].chars().collect();
            let insert_at = if before { col } else { col + 1 };
            let insert_at = insert_at.min(line_len);
            let mut cur = std::mem::take(&mut buf.lines[line]);
            let tail = cur.split_off(insert_at.min(cur.len()));
            cur.extend(chars.iter().copied());
            cur.extend(tail);
            buf.lines[line] = cur;
            if buf.mode == super::Mode::Insert {
                buf.cursor.col = insert_at + chars.len();
            } else {
                buf.cursor.col = insert_at + chars.len().saturating_sub(if chars.is_empty() { 0 } else { 1 });
            }
        } else {
            // multi-line charwise put
            let mut cur = std::mem::take(&mut buf.lines[line]);
            let (mut head, tail) = if before {
                let at = col.min(cur.len());
                let t = cur.split_off(at);
                (cur, t)
            } else {
                let at = (col + 1).min(cur.len());
                let t = cur.split_off(at);
                (cur, t)
            };
            head.extend(parts[0].chars());
            buf.lines[line] = head;
            for (i, p) in parts.iter().enumerate().skip(1) {
                let chars: Vec<char> = if i == parts.len() - 1 {
                    let mut c: Vec<char> = p.chars().collect();
                    c.extend(tail.iter().copied());
                    c
                } else {
                    p.chars().collect()
                };
                buf.lines.insert(line + i, chars);
            }
            let last_line = line + parts.len() - 1;
            let last_col = parts[parts.len() - 1].chars().count().saturating_sub(1);
            buf.cursor = Pos::new(last_line, last_col);
            buf.clamp_cursor();
        }
    }
}
