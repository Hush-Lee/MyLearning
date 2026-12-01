use unicode_width::UnicodeWidthChar;

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Mode {
    Normal,
    Insert,
    VisualChar,
    VisualLine,
}

#[derive(Debug, Clone, PartialEq, Eq, Default)]
pub enum Pending {
    #[default]
    None,
    /// Waiting for second `g` (gg)
    G,
    /// Operator pending: 'd' or 'y', with optional count
    Operator { op: char, count: usize },
    /// Fallback: unknown multi-key, swallow next
    Swallow,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct Pos {
    pub line: usize,
    pub col: usize,
}

impl Pos {
    pub fn new(line: usize, col: usize) -> Self {
        Self { line, col }
    }
}

/// Inclusive-exclusive range over char positions, ordered.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct Range {
    pub start: Pos,
    pub end: Pos,
}

#[derive(Debug, Clone)]
pub struct Snapshot {
    pub lines: Vec<Vec<char>>,
    pub cursor: Pos,
    pub mode: Mode,
}

#[derive(Clone)]
pub struct VimBuf {
    pub lines: Vec<Vec<char>>,
    pub cursor: Pos,
    pub selection_anchor: Option<Pos>,
    pub mode: Mode,
    pub pending: Pending,
    pub count: usize,
    pub register: String,
    pub linewise_register: bool,
    pub readonly: bool,
    undo: Vec<Snapshot>,
    /// Desired column for vertical motion (display width)
    pub sticky_col: Option<usize>,
}

impl std::fmt::Debug for VimBuf {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        f.debug_struct("VimBuf")
            .field("cursor", &self.cursor)
            .field("mode", &self.mode)
            .field("line_count", &self.lines.len())
            .finish()
    }
}

impl Default for VimBuf {
    fn default() -> Self {
        Self::new()
    }
}

impl VimBuf {
    pub fn new() -> Self {
        Self {
            lines: vec![Vec::new()],
            cursor: Pos::new(0, 0),
            selection_anchor: None,
            mode: Mode::Normal,
            pending: Pending::None,
            count: 0,
            register: String::new(),
            linewise_register: false,
            readonly: false,
            undo: Vec::new(),
            sticky_col: None,
        }
    }

    pub fn from_text(text: &str) -> Self {
        let mut b = Self::new();
        b.set_text(text);
        b
    }

    pub fn set_text(&mut self, text: &str) {
        self.lines = text.lines().map(|l| l.chars().collect()).collect();
        if self.lines.is_empty() {
            self.lines.push(Vec::new());
        }
        self.cursor = Pos::new(0, 0);
        self.selection_anchor = None;
        self.mode = Mode::Normal;
        self.undo.clear();
    }

    pub fn text(&self) -> String {
        self.lines
            .iter()
            .map(|l| l.iter().collect::<String>())
            .collect::<Vec<_>>()
            .join("\n")
    }

    pub fn line_count(&self) -> usize {
        self.lines.len()
    }

    pub fn line_len(&self, line: usize) -> usize {
        self.lines.get(line).map(|l| l.len()).unwrap_or(0)
    }

    pub fn line_str(&self, line: usize) -> String {
        self.lines
            .get(line)
            .map(|l| l.iter().collect::<String>())
            .unwrap_or_default()
    }

    pub fn clamp_cursor(&mut self) {
        if self.cursor.line >= self.lines.len() {
            self.cursor.line = self.lines.len().saturating_sub(1);
        }
        let max_col = self.line_len(self.cursor.line);
        let allowed = if self.mode == Mode::Insert {
            max_col
        } else if max_col == 0 {
            0
        } else {
            max_col - 1
        };
        if self.cursor.col > allowed {
            self.cursor.col = allowed;
        }
    }

    pub fn push_undo(&mut self) {
        self.undo.push(Snapshot {
            lines: self.lines.clone(),
            cursor: self.cursor,
            mode: self.mode,
        });
        if self.undo.len() > 100 {
            self.undo.remove(0);
        }
    }

    pub fn undo(&mut self) -> bool {
        if let Some(s) = self.undo.pop() {
            self.lines = s.lines;
            self.cursor = s.cursor;
            self.mode = Mode::Normal;
            self.clamp_cursor();
            true
        } else {
            false
        }
    }

    /// Normalized inclusive-exclusive selection range covering (anchor, cursor).
    pub fn selection(&self) -> Option<Range> {
        let anchor = self.selection_anchor?;
        let cursor = self.cursor;
        match self.mode {
            Mode::VisualLine => {
                let (a, b) = if anchor.line <= cursor.line {
                    (anchor.line, cursor.line)
                } else {
                    (cursor.line, anchor.line)
                };
                Some(Range {
                    start: Pos::new(a, 0),
                    end: Pos::new(b, self.line_len(b)),
                })
            }
            Mode::VisualChar => {
                let (start, end) = order_pos(anchor, cursor);
                // end is inclusive in visual — convert to exclusive by +1 col if same line
                let end = if end.col < self.line_len(end.line) {
                    Pos::new(end.line, end.col + 1)
                } else {
                    Pos::new(end.line, self.line_len(end.line))
                };
                Some(Range { start, end })
            }
            Mode::Insert | Mode::Normal => None,
        }
    }

    /// Extract selected text (or current line if no selection).
    pub fn selection_text(&self) -> String {
        match self.selection() {
            Some(r) => self.range_text(r),
            None => self.line_str(self.cursor.line),
        }
    }

    pub fn range_text(&self, r: Range) -> String {
        if r.start.line == r.end.line {
            let line = &self.lines[r.start.line];
            let s = r.start.col.min(line.len());
            let e = r.end.col.min(line.len()).max(s);
            return line[s..e].iter().collect();
        }
        let mut out = String::new();
        let first = &self.lines[r.start.line];
        let s = r.start.col.min(first.len());
        out.push_str(&first[s..].iter().collect::<String>());
        for li in (r.start.line + 1)..r.end.line {
            out.push('\n');
            out.push_str(&self.lines[li].iter().collect::<String>());
        }
        out.push('\n');
        let last = &self.lines[r.end.line];
        let e = r.end.col.min(last.len());
        out.push_str(&last[..e].iter().collect::<String>());
        out
    }

    /// Visual display width of a line up to col.
    pub fn col_to_width(&self, line: usize, col: usize) -> usize {
        self.lines
            .get(line)
            .map(|l| l.iter().take(col).map(|c| c.width().unwrap_or(0)).sum())
            .unwrap_or(0)
    }

    /// Find the char col whose display width is closest to (not past) `width`.
    pub fn width_to_col(&self, line: usize, width: usize) -> usize {
        let mut acc = 0;
        if let Some(l) = self.lines.get(line) {
            for (i, c) in l.iter().enumerate() {
                let w = c.width().unwrap_or(0);
                if acc + w > width {
                    return i;
                }
                acc += w;
            }
            return l.len();
        }
        0
    }

    pub fn seek(&mut self, line: usize, col: usize) {
        self.cursor.line = line.min(self.lines.len().saturating_sub(1));
        self.cursor.col = col;
        self.clamp_cursor();
        self.sticky_col = None;
    }
}

fn order_pos(a: Pos, b: Pos) -> (Pos, Pos) {
    if (a.line, a.col) <= (b.line, b.col) {
        (a, b)
    } else {
        (b, a)
    }
}
