use ratatui::layout::{Constraint, Direction, Layout, Rect};
use ratatui::style::{Color, Modifier, Style};
use ratatui::text::{Line, Span};
use ratatui::widgets::{Block, Borders, Clear, List, ListItem, ListState, Paragraph, Wrap};
use ratatui::Frame;

use crate::app::{App, Focus, Overlay, PickerMode};
use crate::fuzzy;
use crate::vim::buffer::Range;
use crate::vim::{Mode, VimBuf};

pub fn draw(f: &mut Frame, app: &App) {
    let chunks = Layout::default()
        .direction(Direction::Vertical)
        .constraints([Constraint::Min(3), Constraint::Length(1)])
        .split(f.area());

    let main = Layout::default()
        .direction(Direction::Horizontal)
        .constraints([
            Constraint::Length(28),
            Constraint::Length(36),
            Constraint::Min(20),
        ])
        .split(chunks[0]);

    draw_feeds(f, app, main[0]);
    draw_items(f, app, main[1]);
    draw_reader(f, app, main[2]);
    draw_status(f, app, chunks[1]);

    match &app.overlay {
        Overlay::None => {}
        Overlay::Help => draw_help(f),
        Overlay::Translate { text, scroll } => draw_translate(f, text, *scroll),
        Overlay::Picker {
            query,
            selected,
            candidates,
            mode,
        } => draw_picker(f, query, *selected, candidates, mode),
        Overlay::Cmdline { prompt, input, .. } => draw_cmdline(f, *prompt, input),
        Overlay::ClipEdit { buf, title, .. } => draw_clip_edit(f, buf, title),
        Overlay::Confirm { msg, .. } => draw_confirm(f, msg),
    }
}

fn draw_feeds(f: &mut Frame, app: &App, area: Rect) {
    let focused = app.focus == Focus::Feeds;
    let title = if focused { " ● 订阅 " } else { "   订阅 " };
    let mut items: Vec<ListItem> = Vec::new();
    for (i, feed) in app.feeds.iter().enumerate() {
        let label = if feed.title.is_empty() {
            feed.url.clone()
        } else {
            feed.title.clone()
        };
        let unread = app.db.unread_count(feed.id).unwrap_or(0);
        let tag = if unread > 0 {
            format!(" ({unread})")
        } else {
            String::new()
        };
        let style = if i == app.feed_idx {
            Style::default()
                .fg(Color::Yellow)
                .add_modifier(Modifier::BOLD)
        } else if unread > 0 {
            Style::default().add_modifier(Modifier::BOLD)
        } else {
            Style::default().fg(Color::DarkGray)
        };
        items.push(ListItem::new(Line::from(Span::styled(
            format!("{label}{tag}"),
            style,
        ))));
    }
    if items.is_empty() {
        items.push(ListItem::new(Span::styled(
            "（空） :subscribe <url>",
            Style::default().fg(Color::DarkGray),
        )));
    }
    let mut state = ListState::default();
    if !app.feeds.is_empty() {
        state.select(Some(app.feed_idx));
    }
    let block = Block::default()
        .borders(Borders::ALL)
        .border_style(if focused {
            Style::default().fg(Color::Cyan)
        } else {
            Style::default()
        })
        .title(title);
    let list = List::new(items).block(block).highlight_symbol("› ");
    f.render_stateful_widget(list, area, &mut state);
}

fn draw_items(f: &mut Frame, app: &App, area: Rect) {
    let focused = app.focus == Focus::Items;
    let title = if app.unread_only {
        if focused {
            " ● 条目·未读 "
        } else {
            "   条目·未读 "
        }
    } else if focused {
        " ● 条目 "
    } else {
        "   条目 "
    };
    let mut items: Vec<ListItem> = Vec::new();
    for (i, it) in app.items.iter().enumerate() {
        let mark = if it.is_read { "  " } else { "• " };
        let title_txt = if it.title.is_empty() {
            "(无标题)".to_string()
        } else {
            truncate(&it.title, 32)
        };
        let style = if i == app.item_idx {
            Style::default()
                .fg(Color::Yellow)
                .add_modifier(Modifier::BOLD)
        } else if it.is_read {
            Style::default().fg(Color::DarkGray)
        } else {
            Style::default()
        };
        items.push(ListItem::new(Line::from(Span::styled(
            format!("{mark}{title_txt}"),
            style,
        ))));
    }
    if items.is_empty() {
        items.push(ListItem::new(Span::styled(
            "（无条目）R 刷新",
            Style::default().fg(Color::DarkGray),
        )));
    }
    let mut state = ListState::default();
    if !app.items.is_empty() {
        state.select(Some(app.item_idx));
    }
    let block = Block::default()
        .borders(Borders::ALL)
        .border_style(if focused {
            Style::default().fg(Color::Cyan)
        } else {
            Style::default()
        })
        .title(title);
    let list = List::new(items).block(block).highlight_symbol("› ");
    f.render_stateful_widget(list, area, &mut state);
}

fn draw_reader(f: &mut Frame, app: &App, area: Rect) {
    let focused = app.focus == Focus::Reader;
    let mode = mode_str(app.reader_buf.mode);
    let title = format!(
        " {} {} ",
        if focused { "●" } else { " " },
        if focused {
            format!("正文 · {mode}")
        } else {
            "正文".into()
        }
    );
    let block = Block::default()
        .borders(Borders::ALL)
        .border_style(if focused {
            Style::default().fg(Color::Cyan)
        } else {
            Style::default()
        })
        .title(title);

    let inner_h = area.height.saturating_sub(2) as usize;
    let total = app.reader_buf.line_count();
    let cur = app.reader_buf.cursor.line;
    let start = cur.saturating_sub(inner_h / 2).min(total.saturating_sub(1));
    let end = (start + inner_h).min(total);

    let sel = app.reader_buf.selection();
    let mut lines: Vec<Line> = Vec::new();
    for li in start..end {
        let line_str = app.reader_buf.line_str(li);
        let mut spans: Vec<Span> = Vec::new();
        let line_chars: Vec<char> = line_str.chars().collect();
        for (ci, ch) in line_chars.iter().enumerate() {
            let mut st = Style::default();
            if let Some(r) = sel {
                if pos_in_range(li, ci, r) {
                    st = st.bg(Color::Rgb(40, 60, 90));
                }
            }
            if li == app.reader_buf.cursor.line && ci == app.reader_buf.cursor.col && focused {
                st = st.bg(Color::DarkGray).add_modifier(Modifier::REVERSED);
            }
            spans.push(Span::styled(ch.to_string(), st));
        }
        if spans.is_empty() {
            spans.push(Span::raw(""));
        }
        lines.push(Line::from(spans));
    }
    let para = Paragraph::new(lines)
        .block(block)
        .wrap(Wrap { trim: false });
    f.render_widget(para, area);
}

fn pos_in_range(line: usize, col: usize, r: Range) -> bool {
    let p = (line, col);
    p >= (r.start.line, r.start.col) && p < (r.end.line, r.end.col)
}

fn mode_str(m: Mode) -> &'static str {
    match m {
        Mode::Normal => "NORMAL",
        Mode::Insert => "INSERT",
        Mode::VisualChar => "VISUAL",
        Mode::VisualLine => "V-LINE",
    }
}

fn draw_status(f: &mut Frame, app: &App, area: Rect) {
    let mode = match app.focus {
        Focus::Feeds => "FEEDS",
        Focus::Items => "ITEMS",
        Focus::Reader => mode_str(app.reader_buf.mode),
    };
    let text = format!(" {mode} │ {} ", app.status);
    let para = Paragraph::new(text).style(Style::default().bg(Color::Rgb(30, 30, 40)));
    f.render_widget(para, area);
}

fn draw_cmdline(f: &mut Frame, prompt: char, input: &str) {
    let area = f.area();
    let y = area.height.saturating_sub(2);
    let rect = Rect::new(0, y, area.width, 1);
    let text = format!("{prompt}{input}█");
    let para = Paragraph::new(text).style(Style::default().bg(Color::Black));
    f.render_widget(para, rect);
}

fn draw_translate(f: &mut Frame, text: &str, scroll: usize) {
    let area = f.area();
    let h = ((area.height as f32) * 0.35) as u16;
    let rect = centered_rect(70, h.max(5), area);
    f.render_widget(Clear, rect);
    let block = Block::default()
        .borders(Borders::ALL)
        .title(" 译文 (j/k 滚动, Esc 关闭) ")
        .border_style(Style::default().fg(Color::Magenta));
    let lines: Vec<Line> = text.lines().skip(scroll).map(Line::from).collect();
    let para = Paragraph::new(lines).block(block).wrap(Wrap { trim: false });
    f.render_widget(para, rect);
}

fn draw_picker(
    f: &mut Frame,
    query: &str,
    selected: usize,
    candidates: &[String],
    _mode: &PickerMode,
) {
    let area = f.area();
    let rect = centered_rect(60, (area.height as u16).min(20), area);
    f.render_widget(Clear, rect);

    let block = Block::default()
        .borders(Borders::ALL)
        .title(format!(" 选择笔记 — {query}█ "))
        .border_style(Style::default().fg(Color::Yellow));

    let ranked = fuzzy::rank(query, candidates);
    let mut items: Vec<ListItem> = Vec::new();
    let mut sel_row = 0;
    for (row, (idx, _score)) in ranked.iter().enumerate() {
        let label = candidates.get(*idx).cloned().unwrap_or_default();
        let style = if *idx == selected {
            sel_row = row;
            Style::default()
                .fg(Color::Yellow)
                .add_modifier(Modifier::BOLD)
        } else {
            Style::default()
        };
        items.push(ListItem::new(Line::from(Span::styled(label, style))));
    }
    if items.is_empty() {
        items.push(ListItem::new("（无匹配）"));
    }
    let mut state = ListState::default();
    state.select(Some(sel_row));
    let list = List::new(items).block(block).highlight_symbol("› ");
    f.render_stateful_widget(list, rect, &mut state);
}

fn draw_clip_edit(f: &mut Frame, buf: &VimBuf, title: &str) {
    let area = f.area();
    let rect = centered_rect(70, (area.height as u16).min(16), area);
    f.render_widget(Clear, rect);
    let mode = mode_str(buf.mode);
    let block = Block::default()
        .borders(Borders::ALL)
        .title(format!(
            " 摘录编辑 · {mode} — :w 保存  Esc 取消 — {title} "
        ))
        .border_style(Style::default().fg(Color::Green));
    let mut lines: Vec<Line> = Vec::new();
    for (li, l) in buf.lines.iter().enumerate() {
        let mut spans: Vec<Span> = Vec::new();
        for (ci, ch) in l.iter().enumerate() {
            let mut st = Style::default();
            if li == buf.cursor.line && ci == buf.cursor.col {
                st = st.add_modifier(Modifier::REVERSED);
            }
            spans.push(Span::styled(ch.to_string(), st));
        }
        if spans.is_empty() {
            spans.push(Span::raw(""));
        }
        lines.push(Line::from(spans));
    }
    let para = Paragraph::new(lines).block(block).wrap(Wrap { trim: false });
    f.render_widget(para, rect);
}

fn draw_confirm(f: &mut Frame, msg: &str) {
    let area = f.area();
    let rect = centered_rect(50, 5, area);
    f.render_widget(Clear, rect);
    let block = Block::default()
        .borders(Borders::ALL)
        .title(" 确认 ")
        .border_style(Style::default().fg(Color::Red));
    let para = Paragraph::new(format!("{msg}\n\n  y 确认    n/Esc 取消"))
        .block(block)
        .wrap(Wrap { trim: false });
    f.render_widget(para, rect);
}

fn draw_help(f: &mut Frame) {
    let area = f.area();
    let rect = centered_rect(70, 28, area);
    f.render_widget(Clear, rect);
    let block = Block::default()
        .borders(Borders::ALL)
        .title(" 帮助 — Esc 关闭 ")
        .border_style(Style::default().fg(Color::Cyan));
    let text = "\
全局
  Tab / 1 2 3   切换焦点（订阅 / 条目 / 正文）
  R / u         刷新全部源
  :             命令行    /  搜索    n / N  上下一处
  t             翻译选区（或当前行）
  c             摘录选区 → 编辑 → :w 存入笔记
  q / ?         退出 / 帮助

列表
  j k / gg G    移动
  Enter         打开（订阅→条目 / 条目→正文）
  r             切换已读
  u             未读过滤
  dd / D        退订

正文（vim）
  hjkl wb e 0 $ gg G   移动
  v / V         字符 / 行选择
  y d x p P     复制 删除 粘贴
  i I a A o O   （摘录编辑）插入
  Ctrl-d/u/f/b  翻页
  u             撤销

命令
  :subscribe URL   添加订阅
  :unsubscribe     退订当前
  :open            浏览器打开
  :w / :w PATH     保存摘录
  :clip            模糊选择笔记后保存
  :refresh         刷新
  :import-opml P   导入 OPML
  :tags ID a,b     设置标签
  :q / :wq         退出

摘录格式
  > 引文
  > — 标题 [^N]
  [^N]: 原文 URL";
    let para = Paragraph::new(text).block(block);
    f.render_widget(para, rect);
}

fn centered_rect(pct_x: u16, height: u16, area: Rect) -> Rect {
    let w = (area.width * pct_x / 100).min(area.width.saturating_sub(2));
    let h = height.min(area.height.saturating_sub(2));
    let x = area.x + (area.width.saturating_sub(w)) / 2;
    let y = area.y + (area.height.saturating_sub(h)) / 2;
    Rect::new(x, y, w, h)
}

fn truncate(s: &str, max: usize) -> String {
    let count = s.chars().count();
    if count <= max {
        s.to_string()
    } else {
        let t: String = s.chars().take(max.saturating_sub(1)).collect();
        format!("{t}…")
    }
}
