use super::buffer::{Pos, VimBuf};

/// Horizontal char motion (left/right, with clamp).
pub fn move_left(buf: &mut VimBuf, count: usize) {
    for _ in 0..count {
        if buf.cursor.col == 0 {
            if buf.cursor.line > 0 {
                buf.cursor.line -= 1;
                buf.cursor.col = buf.line_len(buf.cursor.line).saturating_sub(if buf.mode == super::Mode::Insert { 0 } else { 1 });
            }
        } else {
            buf.cursor.col -= 1;
        }
    }
    buf.sticky_col = None;
}

pub fn move_right(buf: &mut VimBuf, count: usize) {
    let is_insert = buf.mode == super::Mode::Insert;
    for _ in 0..count {
        let len = buf.line_len(buf.cursor.line);
        let max = if is_insert { len } else { len.saturating_sub(if len == 0 { 0 } else { 1 }) };
        if buf.cursor.col < max {
            buf.cursor.col += 1;
        } else if !is_insert && buf.cursor.line + 1 < buf.line_count() {
            buf.cursor.line += 1;
            buf.cursor.col = 0;
        }
    }
    buf.sticky_col = None;
}

pub fn move_down(buf: &mut VimBuf, count: usize) {
    let sticky = buf
        .sticky_col
        .unwrap_or_else(|| buf.col_to_width(buf.cursor.line, buf.cursor.col));
    for _ in 0..count {
        if buf.cursor.line + 1 < buf.line_count() {
            buf.cursor.line += 1;
        } else {
            break;
        }
    }
    buf.cursor.col = buf.width_to_col(buf.cursor.line, sticky);
    buf.clamp_cursor();
    buf.sticky_col = Some(sticky);
}

pub fn move_up(buf: &mut VimBuf, count: usize) {
    let sticky = buf
        .sticky_col
        .unwrap_or_else(|| buf.col_to_width(buf.cursor.line, buf.cursor.col));
    for _ in 0..count {
        if buf.cursor.line == 0 {
            break;
        }
        buf.cursor.line -= 1;
    }
    buf.cursor.col = buf.width_to_col(buf.cursor.line, sticky);
    buf.clamp_cursor();
    buf.sticky_col = Some(sticky);
}

pub fn move_line_start(buf: &mut VimBuf) {
    buf.cursor.col = 0;
    buf.sticky_col = None;
}

pub fn move_line_end(buf: &mut VimBuf) {
    let len = buf.line_len(buf.cursor.line);
    buf.cursor.col = if buf.mode == super::Mode::Insert {
        len
    } else {
        len.saturating_sub(if len == 0 { 0 } else { 1 })
    };
    buf.sticky_col = None;
}

pub fn move_file_start(buf: &mut VimBuf) {
    buf.cursor = Pos::new(0, 0);
    buf.clamp_cursor();
    buf.sticky_col = None;
}

pub fn move_file_end(buf: &mut VimBuf) {
    buf.cursor.line = buf.line_count().saturating_sub(1);
    let len = buf.line_len(buf.cursor.line);
    buf.cursor.col = len.saturating_sub(if len == 0 { 0 } else { 1 });
    buf.clamp_cursor();
    buf.sticky_col = None;
}

/// Word forward (simple ASCII-ish + CJK-aware: CJK chars are single words).
pub fn move_word_forward(buf: &mut VimBuf, count: usize) {
    for _ in 0..count {
        let (mut line, mut col) = (buf.cursor.line, buf.cursor.col);
        let len = buf.line_len(line);
        if col >= len {
            // next line
            if line + 1 < buf.line_count() {
                line += 1;
                col = 0;
            } else {
                break;
            }
        }
        let chars: Vec<char> = buf.lines[line].clone();
        if col >= chars.len() {
            buf.cursor = Pos::new(line, col);
            continue;
        }
        let start_class = char_class(chars[col]);
        // skip current word
        while col < chars.len() && char_class(chars[col]) == start_class && start_class != Class::Space
        {
            col += 1;
        }
        // skip spaces
        while col < chars.len() && char_class(chars[col]) == Class::Space {
            col += 1;
        }
        if col >= chars.len() && line + 1 < buf.line_count() {
            line += 1;
            col = 0;
            // skip leading spaces on new line
            let chars: Vec<char> = buf.lines[line].clone();
            while col < chars.len() && char_class(chars[col]) == Class::Space {
                col += 1;
            }
        }
        buf.cursor = Pos::new(line, col.min(buf.line_len(line).saturating_sub(1).max(0)));
        if buf.line_len(line) == 0 {
            buf.cursor.col = 0;
        }
    }
    buf.clamp_cursor();
    buf.sticky_col = None;
}

pub fn move_word_backward(buf: &mut VimBuf, count: usize) {
    for _ in 0..count {
        let (mut line, mut col) = (buf.cursor.line, buf.cursor.col);
        if col == 0 {
            if line == 0 {
                break;
            }
            line -= 1;
            col = buf.line_len(line);
        }
        let chars: Vec<char> = buf.lines[line].clone();
        if col == 0 {
            buf.cursor = Pos::new(line, 0);
            continue;
        }
        col -= 1;
        // skip spaces backwards
        while col > 0 && char_class(chars[col]) == Class::Space {
            col -= 1;
        }
        if char_class(chars[col]) == Class::Space {
            buf.cursor = Pos::new(line, 0);
            continue;
        }
        let cls = char_class(chars[col]);
        while col > 0 && char_class(chars[col - 1]) == cls {
            col -= 1;
        }
        buf.cursor = Pos::new(line, col);
    }
    buf.clamp_cursor();
    buf.sticky_col = None;
}

/// `e` — end of word
pub fn move_word_end(buf: &mut VimBuf, count: usize) {
    for _ in 0..count {
        move_word_forward(buf, 1);
        // step back one word start... simplify: move to last char of current word
        let (line, mut col) = (buf.cursor.line, buf.cursor.col);
        let chars: Vec<char> = buf.lines[line].clone();
        if col >= chars.len() {
            continue;
        }
        let cls = char_class(chars[col]);
        while col + 1 < chars.len() && char_class(chars[col + 1]) == cls {
            col += 1;
        }
        buf.cursor = Pos::new(line, col);
    }
    buf.clamp_cursor();
    buf.sticky_col = None;
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
enum Class {
    Space,
    Word,
    Punct,
    Cjk,
}

fn char_class(c: char) -> Class {
    if c.is_whitespace() {
        Class::Space
    } else if is_cjk(c) {
        Class::Cjk
    } else if c.is_alphanumeric() || c == '_' {
        Class::Word
    } else {
        Class::Punct
    }
}

pub fn is_cjk(c: char) -> bool {
    let cp = c as u32;
    // CJK Unified Ideographs, Extension A, Hangul, Kana, Fullwidth forms
    (0x4E00..=0x9FFF).contains(&cp)
        || (0x3400..=0x4DBF).contains(&cp)
        || (0x3040..=0x30FF).contains(&cp)
        || (0xAC00..=0xD7AF).contains(&cp)
        || (0xFF00..=0xFFEF).contains(&cp)
        || (0x3000..=0x303F).contains(&cp)
}

/// Half-page scroll helpers (operate on cursor line).
pub fn half_page_down(buf: &mut VimBuf, page: usize) {
    move_down(buf, page / 2);
}

pub fn half_page_up(buf: &mut VimBuf, page: usize) {
    move_up(buf, page / 2);
}
