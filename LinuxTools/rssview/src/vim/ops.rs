use super::buffer::{Mode, Pending, Pos, Range, VimBuf};
use super::motion;
use super::register;
use super::KeyOutcome;
use crossterm::event::{KeyCode, KeyEvent, KeyModifiers};

pub fn handle_insert(buf: &mut VimBuf, key: KeyEvent) -> KeyOutcome {
    if buf.readonly {
        return KeyOutcome::Unhandled;
    }
    match key.code {
        KeyCode::Esc => {
            buf.mode = Mode::Normal;
            if buf.cursor.col > 0 {
                buf.cursor.col -= 1;
            }
            buf.clamp_cursor();
            KeyOutcome::Handled
        }
        KeyCode::Char(c) if key.modifiers == KeyModifiers::NONE || key.modifiers == KeyModifiers::SHIFT => {
            buf.push_undo();
            let (l, c0) = (buf.cursor.line, buf.cursor.col);
            let insert_at = c0.min(buf.line_len(l));
            let tail: Vec<char> = buf.lines[l].split_off(insert_at);
            buf.lines[l].push(c);
            buf.lines[l].extend(tail);
            buf.cursor.col += 1;
            KeyOutcome::Handled
        }
        KeyCode::Enter => {
            buf.push_undo();
            let (l, c0) = (buf.cursor.line, buf.cursor.col);
            let at = c0.min(buf.line_len(l));
            let tail: Vec<char> = buf.lines[l].split_off(at);
            buf.lines.insert(l + 1, tail);
            buf.cursor = Pos::new(l + 1, 0);
            KeyOutcome::Handled
        }
        KeyCode::Backspace => {
            if buf.cursor.col > 0 {
                buf.push_undo();
                buf.cursor.col -= 1;
                let l = buf.cursor.line;
                let at = buf.cursor.col;
                if at < buf.lines[l].len() {
                    buf.lines[l].remove(at);
                }
            } else if buf.cursor.line > 0 {
                buf.push_undo();
                let l = buf.cursor.line;
                let prev_len = buf.line_len(l - 1);
                let cur = std::mem::take(&mut buf.lines[l]);
                buf.lines.remove(l);
                buf.lines[l - 1].extend(cur);
                buf.cursor = Pos::new(l - 1, prev_len);
            }
            KeyOutcome::Handled
        }
        _ => KeyOutcome::Handled, // swallow other keys in insert
    }
}

pub fn handle_normal_or_visual(buf: &mut VimBuf, key: KeyEvent) -> KeyOutcome {
    // Ctrl keys first
    if key.modifiers.contains(KeyModifiers::CONTROL) {
        return match key.code {
            KeyCode::Char('d') => {
                motion::half_page_down(buf, 20);
                KeyOutcome::Handled
            }
            KeyCode::Char('u') => {
                motion::half_page_up(buf, 20);
                KeyOutcome::Handled
            }
            KeyCode::Char('f') => {
                motion::half_page_down(buf, 40);
                KeyOutcome::Handled
            }
            KeyCode::Char('b') => {
                motion::half_page_up(buf, 40);
                KeyOutcome::Handled
            }
            KeyCode::Char('r') => {
                // no redo
                KeyOutcome::Handled
            }
            _ => KeyOutcome::Unhandled,
        };
    }

    // Count prefix
    if let KeyCode::Char(c @ '1'..='9') = key.code {
        if buf.pending == Pending::None {
            buf.count = buf.count * 10 + (c as usize - '0' as usize);
            return KeyOutcome::Handled;
        }
    }
    if let KeyCode::Char('0') = key.code {
        if buf.count > 0 {
            buf.count *= 10;
            return KeyOutcome::Handled;
        }
    }

    // Pending multi-key
    match buf.pending.clone() {
        Pending::G => {
            buf.pending = Pending::None;
            let n = take_count(buf);
            return match key.code {
                KeyCode::Char('g') => {
                    for _ in 0..n.max(1) {
                        motion::move_file_start(buf);
                    }
                    KeyOutcome::Handled
                }
                _ => KeyOutcome::Unhandled,
            };
        }
        Pending::Swallow => {
            buf.pending = Pending::None;
            return KeyOutcome::Handled;
        }
        Pending::Operator { op, count: op_count } => {
            buf.pending = Pending::None;
            let n = take_count(buf).max(op_count).max(1);
            // doubled operator = linewise (dd / yy / 2dd)
            if let KeyCode::Char(c) = key.code {
                if c == op {
                    return linewise_op(buf, op, n);
                }
            }
            return handle_operator_motion(buf, op, n, key);
        }
        Pending::None => {}
    }

    match key.code {
        KeyCode::Esc => {
            if buf.mode != Mode::Normal {
                buf.mode = Mode::Normal;
                buf.selection_anchor = None;
                return KeyOutcome::Handled;
            }
            return KeyOutcome::Unhandled; // let app close overlays
        }
        KeyCode::Char('g') => {
            buf.pending = Pending::G;
            KeyOutcome::Pending
        }
        KeyCode::Char(':') => {
            buf.count = 0;
            KeyOutcome::OpenCmdline(':')
        }
        KeyCode::Char('/') => {
            buf.count = 0;
            KeyOutcome::OpenCmdline('/')
        }
        KeyCode::Char('q') => return KeyOutcome::Quit,
        // --- motions ---
        KeyCode::Char('h') | KeyCode::Left => {
            let n = take_count(buf);
            motion::move_left(buf, n);
            after_motion(buf);
            KeyOutcome::Handled
        }
        KeyCode::Char('l') | KeyCode::Right => {
            let n = take_count(buf);
            motion::move_right(buf, n);
            after_motion(buf);
            KeyOutcome::Handled
        }
        KeyCode::Char('j') | KeyCode::Down => {
            let n = take_count(buf);
            motion::move_down(buf, n);
            after_motion(buf);
            KeyOutcome::Handled
        }
        KeyCode::Char('k') | KeyCode::Up => {
            let n = take_count(buf);
            motion::move_up(buf, n);
            after_motion(buf);
            KeyOutcome::Handled
        }
        KeyCode::Char('0') | KeyCode::Home => {
            motion::move_line_start(buf);
            after_motion(buf);
            KeyOutcome::Handled
        }
        KeyCode::Char('$') | KeyCode::End => {
            motion::move_line_end(buf);
            after_motion(buf);
            KeyOutcome::Handled
        }
        KeyCode::Char('G') => {
            let n = buf.count;
            buf.count = 0;
            if n > 0 {
                buf.seek(n.saturating_sub(1), 0);
            } else {
                motion::move_file_end(buf);
            }
            after_motion(buf);
            KeyOutcome::Handled
        }
        KeyCode::Char('w') => {
            let n = take_count(buf);
            motion::move_word_forward(buf, n);
            after_motion(buf);
            KeyOutcome::Handled
        }
        KeyCode::Char('b') => {
            let n = take_count(buf);
            motion::move_word_backward(buf, n);
            after_motion(buf);
            KeyOutcome::Handled
        }
        KeyCode::Char('e') => {
            let n = take_count(buf);
            motion::move_word_end(buf, n);
            after_motion(buf);
            KeyOutcome::Handled
        }
        KeyCode::Char('H') => {
            motion::move_file_start(buf);
            after_motion(buf);
            KeyOutcome::Handled
        }
        // --- modes ---
        KeyCode::Char('v') => {
            if buf.mode == Mode::VisualChar {
                buf.mode = Mode::Normal;
                buf.selection_anchor = None;
            } else {
                buf.mode = Mode::VisualChar;
                buf.selection_anchor = Some(buf.cursor);
            }
            KeyOutcome::Handled
        }
        KeyCode::Char('V') => {
            if buf.mode == Mode::VisualLine {
                buf.mode = Mode::Normal;
                buf.selection_anchor = None;
            } else {
                buf.mode = Mode::VisualLine;
                buf.selection_anchor = Some(buf.cursor);
            }
            KeyOutcome::Handled
        }
        // --- operators ---
        KeyCode::Char('d') | KeyCode::Char('y') => {
            if buf.readonly && key.code == KeyCode::Char('d') {
                // allow yank in readonly, block delete
                return KeyOutcome::Unhandled;
            }
            let op = match key.code {
                KeyCode::Char('d') => 'd',
                _ => 'y',
            };
            let n = buf.count.max(1);
            // doubled operator = linewise
            if let Pending::Operator { op: prev, count: _ } = buf.pending.clone() {
                if prev == op {
                    buf.pending = Pending::None;
                    return linewise_op(buf, op, n);
                }
            }
            // In visual mode, operator applies to selection
            if buf.mode == Mode::VisualChar || buf.mode == Mode::VisualLine {
                return visual_op(buf, op);
            }
            buf.pending = Pending::Operator { op, count: n };
            KeyOutcome::Pending
        }
        KeyCode::Char('x') => {
            if buf.readonly {
                return KeyOutcome::Unhandled;
            }
            let n = take_count(buf).max(1);
            buf.push_undo();
            let l = buf.cursor.line;
            let mut deleted = String::new();
            for _ in 0..n {
                if buf.cursor.col < buf.lines[l].len() {
                    deleted.push(buf.lines[l].remove(buf.cursor.col));
                } else {
                    break;
                }
            }
            buf.register = deleted;
            buf.linewise_register = false;
            buf.clamp_cursor();
            KeyOutcome::Delete
        }
        KeyCode::Char('p') | KeyCode::Char('P') => {
            if buf.readonly {
                return KeyOutcome::Unhandled;
            }
            register::put(buf, key.code == KeyCode::Char('P'));
            KeyOutcome::Handled
        }
        KeyCode::Char('u') => {
            if buf.readonly {
                return KeyOutcome::Unhandled;
            }
            buf.undo();
            KeyOutcome::Handled
        }
        // --- insert entries ---
        KeyCode::Char('i') | KeyCode::Char('I') | KeyCode::Char('a') | KeyCode::Char('A')
        | KeyCode::Char('o') | KeyCode::Char('O') => {
            if buf.readonly {
                return KeyOutcome::Unhandled;
            }
            enter_insert(buf, key.code);
            KeyOutcome::Handled
        }
        KeyCode::PageDown => {
            motion::half_page_down(buf, 40);
            after_motion(buf);
            KeyOutcome::Handled
        }
        KeyCode::PageUp => {
            motion::half_page_up(buf, 40);
            after_motion(buf);
            KeyOutcome::Handled
        }
        _ => KeyOutcome::Unhandled,
    }
}

fn take_count(buf: &mut VimBuf) -> usize {
    let n = buf.count.max(1);
    buf.count = 0;
    n
}

fn after_motion(buf: &mut VimBuf) {
    if buf.mode == Mode::VisualChar || buf.mode == Mode::VisualLine {
        // selection extends automatically via anchor
        buf.clamp_cursor();
    } else {
        buf.clamp_cursor();
    }
}

fn enter_insert(buf: &mut VimBuf, code: KeyCode) {
    buf.mode = Mode::Insert;
    match code {
        KeyCode::Char('i') => {}
        KeyCode::Char('I') => buf.cursor.col = 0,
        KeyCode::Char('a') => {
            let len = buf.line_len(buf.cursor.line);
            if buf.cursor.col < len {
                buf.cursor.col += 1;
            }
        }
        KeyCode::Char('A') => buf.cursor.col = buf.line_len(buf.cursor.line),
        KeyCode::Char('o') => {
            buf.push_undo();
            let l = buf.cursor.line;
            buf.lines.insert(l + 1, Vec::new());
            buf.cursor = Pos::new(l + 1, 0);
        }
        KeyCode::Char('O') => {
            buf.push_undo();
            let l = buf.cursor.line;
            buf.lines.insert(l, Vec::new());
            buf.cursor = Pos::new(l, 0);
        }
        _ => {}
    }
}

fn handle_operator_motion(buf: &mut VimBuf, op: char, n: usize, key: KeyEvent) -> KeyOutcome {
    if buf.readonly && op == 'd' {
        return KeyOutcome::Unhandled;
    }
    let start = buf.cursor;
    match key.code {
        KeyCode::Char('w') => {
            for _ in 0..n {
                motion::move_word_forward(buf, 1);
            }
            let end = buf.cursor;
            buf.cursor = start;
            return apply_range_op(buf, op, order(start, end, true), false);
        }
        KeyCode::Char('b') => {
            for _ in 0..n {
                motion::move_word_backward(buf, 1);
            }
            let end = buf.cursor;
            buf.cursor = start;
            return apply_range_op(buf, op, order(start, end, true), false);
        }
        KeyCode::Char('e') => {
            for _ in 0..n {
                motion::move_word_end(buf, 1);
            }
            let mut end = buf.cursor;
            end.col = (end.col + 1).min(buf.line_len(end.line));
            buf.cursor = start;
            return apply_range_op(buf, op, order(start, end, true), false);
        }
        KeyCode::Char('h') | KeyCode::Left => {
            let s = start;
            motion::move_left(buf, n);
            let e = s;
            let s2 = buf.cursor;
            buf.cursor = start;
            return apply_range_op(buf, op, order(s2, e, true), false);
        }
        KeyCode::Char('l') | KeyCode::Right => {
            motion::move_right(buf, n);
            let mut end = buf.cursor;
            end.col = (end.col + 1).min(buf.line_len(end.line));
            buf.cursor = start;
            return apply_range_op(buf, op, order(start, end, true), false);
        }
        KeyCode::Char('j') | KeyCode::Down => {
            motion::move_down(buf, n);
            let end = buf.cursor;
            buf.cursor = start;
            return apply_range_op(buf, op, order(start, end, true), true);
        }
        KeyCode::Char('k') | KeyCode::Up => {
            motion::move_up(buf, n);
            let e = buf.cursor;
            buf.cursor = start;
            return apply_range_op(buf, op, order(start, e, true), true);
        }
        KeyCode::Char('0') | KeyCode::Home => {
            motion::move_line_start(buf);
            let e = buf.cursor;
            buf.cursor = start;
            return apply_range_op(buf, op, order(start, e, true), false);
        }
        KeyCode::Char('$') | KeyCode::End => {
            motion::move_line_end(buf);
            let mut end = buf.cursor;
            end.col = end.col.saturating_add(1).min(buf.line_len(end.line));
            buf.cursor = start;
            return apply_range_op(buf, op, order(start, end, true), false);
        }
        KeyCode::Char('G') => {
            motion::move_file_end(buf);
            let mut end = buf.cursor;
            end.col = buf.line_len(end.line);
            buf.cursor = start;
            return apply_range_op(buf, op, order(start, end, true), true);
        }
        KeyCode::Char('g') => {
            motion::move_file_start(buf);
            let e = buf.cursor;
            buf.cursor = start;
            return apply_range_op(buf, op, order(start, e, true), true);
        }
        _ => {
            buf.cursor = start;
            KeyOutcome::Unhandled
        }
    }
}

fn order(a: Pos, b: Pos, _inc: bool) -> Range {
    if (a.line, a.col) <= (b.line, b.col) {
        Range { start: a, end: b }
    } else {
        Range { start: b, end: a }
    }
}

fn apply_range_op(buf: &mut VimBuf, op: char, r: Range, linewise: bool) -> KeyOutcome {
    let text = if linewise {
        let (a, b) = if r.start.line <= r.end.line {
            (r.start.line, r.end.line)
        } else {
            (r.end.line, r.start.line)
        };
        let mut s = String::new();
        for l in a..=b.min(buf.line_count().saturating_sub(1)) {
            s.push_str(&buf.line_str(l));
            s.push('\n');
        }
        s
    } else {
        // ensure end is exclusive for range_text when equal cursor
        let mut e = r.end;
        if e == r.start {
            e.col = (e.col + 1).min(buf.line_len(e.line));
        }
        // if end is at col 0 of next "position" from motion l/w, it's already exclusive-ish
        buf.range_text(Range { start: r.start, end: e })
    };

    buf.register = text;
    buf.linewise_register = linewise;

    match op {
        'y' => {
            // yank: restore cursor to start
            buf.cursor = r.start;
            buf.clamp_cursor();
            KeyOutcome::Yank(buf.register.clone())
        }
        'd' => {
            buf.push_undo();
            delete_range(buf, &r, linewise);
            buf.mode = Mode::Normal;
            buf.selection_anchor = None;
            KeyOutcome::Delete
        }
        _ => KeyOutcome::Unhandled,
    }
}

fn delete_range(buf: &mut VimBuf, r: &Range, linewise: bool) {
    let (mut a, mut b) = (r.start, r.end);
    if (a.line, a.col) > (b.line, b.col) {
        std::mem::swap(&mut a, &mut b);
    }
    if linewise {
        let last = b.line.min(buf.line_count().saturating_sub(1));
        for l in (a.line..=last).rev() {
            if l < buf.lines.len() {
                buf.lines.remove(l);
            }
        }
        if buf.lines.is_empty() {
            buf.lines.push(Vec::new());
        }
        buf.cursor = Pos::new(a.line.min(buf.lines.len() - 1), 0);
    } else {
        if a.line == b.line {
            let len = buf.line_len(a.line);
            let s = a.col.min(len);
            let e = b.col.min(len).max(s);
            let e = if e == s { (e + 1).min(len) } else { e };
            for _ in s..e {
                if s < buf.lines[a.line].len() {
                    buf.lines[a.line].remove(s);
                }
            }
            buf.cursor = Pos::new(a.line, s.min(buf.line_len(a.line).saturating_sub(1)));
        } else {
            let first_len = buf.line_len(a.line);
            let s = a.col.min(first_len);
            let tail: Vec<char> = {
                let last = &buf.lines[b.line];
                let e = b.col.min(last.len());
                last[e..].to_vec()
            };
            buf.lines[a.line].truncate(s);
            buf.lines[a.line].extend(tail);
            for l in (a.line + 1..=b.line).rev() {
                if l < buf.lines.len() {
                    buf.lines.remove(l);
                }
            }
            buf.cursor = Pos::new(a.line, s.min(buf.line_len(a.line).saturating_sub(1)));
        }
    }
    if buf.lines.is_empty() {
        buf.lines.push(Vec::new());
    }
    buf.clamp_cursor();
}

fn visual_op(buf: &mut VimBuf, op: char) -> KeyOutcome {
    let r = match buf.selection() {
        Some(r) => r,
        None => return KeyOutcome::Unhandled,
    };
    let linewise = buf.mode == Mode::VisualLine;
    let outcome = apply_range_op(buf, op, r, linewise);
    if matches!(outcome, KeyOutcome::Yank(_)) {
        buf.mode = Mode::Normal;
        buf.selection_anchor = None;
    }
    outcome
}

fn linewise_op(buf: &mut VimBuf, op: char, n: usize) -> KeyOutcome {
    let start = buf.cursor;
    let end = Pos::new(
        (buf.cursor.line + n - 1).min(buf.line_count() - 1),
        0,
    );
    let r = Range { start, end };
    // make end inclusive of full lines
    let mut r = r;
    r.end.col = buf.line_len(r.end.line);
    apply_range_op(buf, op, r, true)
}
