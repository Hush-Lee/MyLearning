use anyhow::Result;
use crossterm::event::{KeyCode, KeyEvent, KeyModifiers};

use crate::app::{App, ClipDraft, ConfirmAction, Focus, Overlay, PickerMode};
use crate::vim::{self, KeyOutcome, Mode};

pub fn handle_key(app: &mut App, key: KeyEvent) -> Result<()> {
    // Overlay-first dispatch
    match &mut app.overlay {
        Overlay::None => {}
        Overlay::Cmdline { .. } => return handle_cmdline(app, key),
        Overlay::Picker { .. } => return handle_picker(app, key),
        Overlay::Translate { .. } => return handle_translate(app, key),
        Overlay::Help => {
            app.overlay = Overlay::None;
            return Ok(());
        }
        Overlay::ClipEdit { .. } => return handle_clip_edit(app, key),
        Overlay::Confirm { .. } => return handle_confirm(app, key),
    }

    // Global keys that work in any pane
    match key.code {
        KeyCode::Char('?') if key.modifiers == KeyModifiers::NONE => {
            app.overlay = Overlay::Help;
            return Ok(());
        }
        KeyCode::Char(':') if app.focus != Focus::Reader || app.reader_buf.mode == Mode::Normal => {
            app.overlay = Overlay::Cmdline {
                prompt: ':',
                input: String::new(),
                cursor: 0,
            };
            return Ok(());
        }
        KeyCode::Char('/') if app.focus != Focus::Reader || app.reader_buf.mode == Mode::Normal => {
            app.overlay = Overlay::Cmdline {
                prompt: '/',
                input: String::new(),
                cursor: 0,
            };
            return Ok(());
        }
        KeyCode::Tab => {
            app.focus = match app.focus {
                Focus::Feeds => Focus::Items,
                Focus::Items => Focus::Reader,
                Focus::Reader => Focus::Feeds,
            };
            app.status = format!("焦点: {:?}", app.focus);
            return Ok(());
        }
        KeyCode::BackTab => {
            app.focus = match app.focus {
                Focus::Feeds => Focus::Reader,
                Focus::Items => Focus::Feeds,
                Focus::Reader => Focus::Items,
            };
            return Ok(());
        }
        KeyCode::Char('1') if key.modifiers == KeyModifiers::NONE && app.focus != Focus::Reader => {
            app.focus = Focus::Feeds;
            return Ok(());
        }
        KeyCode::Char('2') if key.modifiers == KeyModifiers::NONE && app.focus != Focus::Reader => {
            app.focus = Focus::Items;
            return Ok(());
        }
        KeyCode::Char('3') if key.modifiers == KeyModifiers::NONE && app.focus != Focus::Reader => {
            app.focus = Focus::Reader;
            return Ok(());
        }
        KeyCode::Char('R') => {
            app.status = "刷新中…".into();
            app.refresh_all()?;
            return Ok(());
        }
        KeyCode::Char('t') if app.focus == Focus::Reader && app.reader_buf.mode == Mode::Normal => {
            app.run_translate();
            return Ok(());
        }
        KeyCode::Char('c')
            if app.focus == Focus::Reader
                && (app.reader_buf.mode == Mode::VisualChar
                    || app.reader_buf.mode == Mode::VisualLine
                    || app.reader_buf.mode == Mode::Normal) =>
        {
            app.clip_selection();
            return Ok(());
        }
        _ => {}
    }

    match app.focus {
        Focus::Feeds => handle_feeds(app, key),
        Focus::Items => handle_items(app, key),
        Focus::Reader => handle_reader(app, key),
    }
}

fn handle_feeds(app: &mut App, key: KeyEvent) -> Result<()> {
    match key.code {
        KeyCode::Char('q') => {
            app.should_quit = true;
        }
        KeyCode::Char('j') | KeyCode::Down => {
            if app.feed_idx + 1 < app.feeds.len() {
                app.feed_idx += 1;
                app.reload_items()?;
            }
        }
        KeyCode::Char('k') | KeyCode::Up => {
            if app.feed_idx > 0 {
                app.feed_idx -= 1;
                app.reload_items()?;
            }
        }
        KeyCode::Char('g') => {
            app.feed_idx = 0;
            app.reload_items()?;
        }
        KeyCode::Char('G') => {
            app.feed_idx = app.feeds.len().saturating_sub(1);
            app.reload_items()?;
        }
        KeyCode::Enter => {
            app.focus = Focus::Items;
            app.reload_items()?;
        }
        KeyCode::Char('u') => {
            app.unread_only = !app.unread_only;
            app.reload_items()?;
            app.status = if app.unread_only {
                "只看未读".into()
            } else {
                "显示全部".into()
            };
        }
        KeyCode::Char('d') | KeyCode::Char('D') => {
            app.unsubscribe_current()?;
        }
        KeyCode::Char('r') => {
            for it in &app.items {
                let _ = app.db.set_read(it.id, true);
            }
            app.reload_items()?;
            app.status = "已全部标为已读".into();
        }
        _ => {}
    }
    Ok(())
}

fn handle_items(app: &mut App, key: KeyEvent) -> Result<()> {
    match key.code {
        KeyCode::Char('q') => {
            app.should_quit = true;
        }
        KeyCode::Char('j') | KeyCode::Down => {
            if app.item_idx + 1 < app.items.len() {
                app.item_idx += 1;
            }
        }
        KeyCode::Char('k') | KeyCode::Up => {
            if app.item_idx > 0 {
                app.item_idx -= 1;
            }
        }
        KeyCode::Char('g') => {
            app.item_idx = 0;
        }
        KeyCode::Char('G') => {
            app.item_idx = app.items.len().saturating_sub(1);
        }
        KeyCode::Enter => {
            app.open_item()?;
        }
        KeyCode::Char('r') => {
            if let Some(it) = app.items.get(app.item_idx) {
                let id = it.id;
                let read = it.is_read;
                app.db.set_read(id, !read)?;
                app.reload_items()?;
            }
        }
        KeyCode::Char('u') => {
            app.unread_only = !app.unread_only;
            app.reload_items()?;
        }
        _ => {}
    }
    Ok(())
}

fn handle_reader(app: &mut App, key: KeyEvent) -> Result<()> {
    let outcome = vim::handle_key(&mut app.reader_buf, key);
    match outcome {
        KeyOutcome::Unhandled => {
            if key.code == KeyCode::Char('q') && app.reader_buf.mode == Mode::Normal {
                app.should_quit = true;
            }
        }
        KeyOutcome::Quit => {
            app.should_quit = true;
        }
        KeyOutcome::OpenCmdline(':') => {
            app.overlay = Overlay::Cmdline {
                prompt: ':',
                input: String::new(),
                cursor: 0,
            };
        }
        KeyOutcome::OpenCmdline('/') => {
            app.overlay = Overlay::Cmdline {
                prompt: '/',
                input: String::new(),
                cursor: 0,
            };
        }
        KeyOutcome::Yank(text) => {
            app.status = format!("已复制 {} 字", text.chars().count());
        }
        KeyOutcome::Delete => {
            app.status = "已删除".into();
        }
        _ => {}
    }
    Ok(())
}

// ---------- cmdline ----------

fn handle_cmdline(app: &mut App, key: KeyEvent) -> Result<()> {
    let (prompt, input) = match &mut app.overlay {
        Overlay::Cmdline {
            prompt,
            input,
            cursor: _,
        } => (*prompt, input),
        _ => return Ok(()),
    };
    match key.code {
        KeyCode::Esc => {
            // Restore clip editor if a draft is pending.
            if let Some(d) = app.clip_draft.take() {
                let mut buf = vim::VimBuf::from_text(&d.text);
                buf.readonly = false;
                app.overlay = Overlay::ClipEdit {
                    buf,
                    title: d.title,
                    url: d.url,
                };
                app.status = "回到摘录编辑".into();
            } else {
                app.overlay = Overlay::None;
            }
        }
        KeyCode::Enter => {
            let cmd = input.clone();
            app.overlay = Overlay::None;
            if prompt == '/' {
                app.clip_draft = None;
                run_search(app, &cmd)?;
            } else {
                run_ex(app, &cmd)?;
            }
        }
        KeyCode::Backspace => {
            input.pop();
        }
        KeyCode::Char(c) => {
            input.push(c);
        }
        _ => {}
    }
    Ok(())
}

fn run_search(app: &mut App, q: &str) -> Result<()> {
    if q.is_empty() {
        return Ok(());
    }
    match app.focus {
        Focus::Feeds => {
            let mut hit = None;
            for (i, f) in app.feeds.iter().enumerate() {
                let hay = format!("{} {}", f.title, f.url);
                if hay.to_lowercase().contains(&q.to_lowercase()) {
                    hit = Some((i, f.title.clone()));
                    break;
                }
            }
            match hit {
                Some((i, title)) => {
                    app.feed_idx = i;
                    app.reload_items()?;
                    app.status = format!("命中 {}", title);
                }
                None => app.status = format!("未找到 {q}"),
            }
        }
        Focus::Items => {
            for (i, it) in app.items.iter().enumerate() {
                if it.title.to_lowercase().contains(&q.to_lowercase()) {
                    app.item_idx = i;
                    app.status = format!("命中 {}", it.title);
                    return Ok(());
                }
            }
            app.status = format!("未找到 {q}");
        }
        Focus::Reader => {
            let text = app.reader_text.to_lowercase();
            let ql = q.to_lowercase();
            if let Some(pos) = text.find(&ql) {
                let mut line = 0;
                let mut col = 0;
                let mut seen = 0;
                for (li, l) in app.reader_buf.lines.iter().enumerate() {
                    let line_str: String = l.iter().collect();
                    if seen + line_str.len() >= pos {
                        let mut acc = 0;
                        for (ci, ch) in line_str.chars().enumerate() {
                            if seen + acc >= pos {
                                col = ci;
                                break;
                            }
                            acc += ch.len_utf8();
                            col = ci + 1;
                        }
                        line = li;
                        break;
                    }
                    seen += line_str.len() + 1;
                    line = li + 1;
                }
                app.reader_buf.seek(line, col);
                app.status = format!("命中「{q}」");
            } else {
                app.status = format!("未找到 {q}");
            }
        }
    }
    Ok(())
}

/// Resolve the text/title/url to save for a `:w`-style command.
fn take_clip_payload(app: &mut App) -> (String, String, String) {
    if let Some(d) = app.clip_draft.take() {
        if let Overlay::ClipEdit { buf, title, url } = &app.overlay {
            return (buf.text(), title.clone(), url.clone());
        }
        return (d.text, d.title, d.url);
    }
    if let Overlay::ClipEdit { buf, title, url } = &app.overlay {
        return (buf.text(), title.clone(), url.clone());
    }
    let text = app.reader_buf.selection_text();
    let (title, url) = match &app.current_item {
        Some(it) => (it.title.clone(), it.link.clone()),
        None => (String::new(), String::new()),
    };
    (text, title, url)
}

fn run_ex(app: &mut App, cmd: &str) -> Result<()> {
    let cmd = cmd.trim();
    let mut parts = cmd.splitn(2, char::is_whitespace);
    let head = parts.next().unwrap_or("");
    let rest = parts.next().unwrap_or("").trim();
    match head {
        "q" | "quit" => {
            app.clip_draft = None;
            app.should_quit = true;
        }
        "q!" | "quit!" => {
            app.clip_draft = None;
            app.should_quit = true;
        }
        "wq" => {
            let (text, title, url) = take_clip_payload(app);
            app.overlay = Overlay::None;
            if !text.trim().is_empty() {
                app.save_clip_text(&text, &title, &url)?;
            }
            app.should_quit = true;
        }
        "w" | "write" | "w!" | "write!" => {
            let (text, title, url) = take_clip_payload(app);
            if let Overlay::ClipEdit { .. } = app.overlay {
                app.overlay = Overlay::None;
            }
            if text.trim().is_empty() {
                app.status = "没有可保存的内容".into();
            } else if rest.is_empty() {
                app.save_clip_text(&text, &title, &url)?;
            } else {
                app.save_clip_to(rest, &text, &title, &url)?;
            }
        }
        "clip" => {
            let (text, title, url) = take_clip_payload(app);
            if let Overlay::ClipEdit { .. } = app.overlay {
                app.overlay = Overlay::None;
            }
            if text.trim().is_empty() {
                app.status = "没有选中文字".into();
            } else {
                app.open_picker_for_clip(text, title, url)?;
            }
        }
        "sub" | "subscribe" => {
            app.subscribe(rest)?;
        }
        "unsub" | "unsubscribe" => {
            app.unsubscribe_current()?;
        }
        "open" => {
            app.open_current_link();
        }
        "refresh" => {
            app.refresh_all()?;
        }
        "import-opml" => {
            if rest.is_empty() {
                app.status = "用法: :import-opml <path>".into();
            } else {
                let feeds = crate::opml::parse_opml(std::path::Path::new(rest))?;
                let n = feeds.len();
                for (title, url) in &feeds {
                    app.db.add_feed(url, title, "")?;
                }
                app.reload_feeds()?;
                app.status = format!("已导入 {n} 个源");
            }
        }
        "tags" => {
            let mut it = rest.splitn(2, char::is_whitespace);
            let id: i64 = it.next().unwrap_or("").parse().unwrap_or(0);
            let tags = it.next().unwrap_or("");
            if id > 0 {
                app.db.set_feed_tags(id, tags)?;
                app.reload_feeds()?;
                app.status = format!("已设置 tags={tags}");
            } else {
                app.status = "用法: :tags <feed_id> <a,b,c>".into();
            }
        }
        "help" => {
            app.overlay = Overlay::Help;
        }
        "" => {}
        other => {
            app.status = format!("未知命令: {other}");
        }
    }
    Ok(())
}

// ---------- picker ----------

fn handle_picker(app: &mut App, key: KeyEvent) -> Result<()> {
    match key.code {
        KeyCode::Esc => {
            app.overlay = Overlay::None;
            app.status = "已取消".into();
        }
        KeyCode::Enter => {
            let (mode, pick) = match &app.overlay {
                Overlay::Picker {
                    mode,
                    selected,
                    candidates,
                    ..
                } => (mode.clone(), candidates.get(*selected).cloned()),
                _ => return Ok(()),
            };
            app.overlay = Overlay::None;
            match (mode, pick) {
                (
                    PickerMode::SaveClip {
                        clip_text,
                        title,
                        url,
                    },
                    Some(rel),
                ) => {
                    let default_rel = app.cfg.default_note.trim_end_matches(".md").to_string();
                    if rel == default_rel {
                        app.save_clip_text(&clip_text, &title, &url)?;
                    } else {
                        app.save_clip_to(&rel, &clip_text, &title, &url)?;
                    }
                }
                (PickerMode::NewNote, Some(_)) => {}
                _ => app.status = "未选择".into(),
            }
        }
        KeyCode::Down | KeyCode::Char('j') if key.modifiers == KeyModifiers::NONE => {
            if let Overlay::Picker {
                selected,
                candidates,
                query,
                ..
            } = &mut app.overlay
            {
                let filtered = crate::fuzzy::rank(query, candidates);
                if !filtered.is_empty() {
                    let cur_pos = filtered
                        .iter()
                        .position(|(i, _)| *i == *selected)
                        .unwrap_or(0);
                    let next = (cur_pos + 1) % filtered.len();
                    *selected = filtered[next].0;
                }
            }
        }
        KeyCode::Up | KeyCode::Char('k') if key.modifiers == KeyModifiers::NONE => {
            if let Overlay::Picker {
                selected,
                candidates,
                query,
                ..
            } = &mut app.overlay
            {
                let filtered = crate::fuzzy::rank(query, candidates);
                if !filtered.is_empty() {
                    let cur_pos = filtered
                        .iter()
                        .position(|(i, _)| *i == *selected)
                        .unwrap_or(0);
                    let next = if cur_pos == 0 {
                        filtered.len() - 1
                    } else {
                        cur_pos - 1
                    };
                    *selected = filtered[next].0;
                }
            }
        }
        KeyCode::Backspace | KeyCode::Char(_) => {
            if let Overlay::Picker {
                query,
                selected,
                candidates,
                ..
            } = &mut app.overlay
            {
                if key.code == KeyCode::Backspace {
                    query.pop();
                } else if let KeyCode::Char(c) = key.code {
                    query.push(c);
                }
                let filtered = crate::fuzzy::rank(query, candidates);
                *selected = filtered.first().map(|(i, _)| *i).unwrap_or(0);
            }
        }
        _ => {}
    }
    Ok(())
}

// ---------- translate ----------

fn handle_translate(app: &mut App, key: KeyEvent) -> Result<()> {
    match key.code {
        KeyCode::Esc | KeyCode::Char('q') => {
            app.overlay = Overlay::None;
        }
        KeyCode::Char('j') | KeyCode::Down => {
            if let Overlay::Translate { scroll, .. } = &mut app.overlay {
                *scroll += 1;
            }
        }
        KeyCode::Char('k') | KeyCode::Up => {
            if let Overlay::Translate { scroll, .. } = &mut app.overlay {
                *scroll = scroll.saturating_sub(1);
            }
        }
        _ => {}
    }
    Ok(())
}

// ---------- clip edit ----------

fn handle_clip_edit(app: &mut App, key: KeyEvent) -> Result<()> {
    let is_normal_colon = key.code == KeyCode::Char(':')
        && key.modifiers == KeyModifiers::NONE
        && matches!(&app.overlay, Overlay::ClipEdit { buf, .. } if buf.mode == Mode::Normal);

    if is_normal_colon {
        if let Overlay::ClipEdit {
            buf,
            title,
            url,
        } = &app.overlay
        {
            app.clip_draft = Some(ClipDraft {
                text: buf.text(),
                title: title.clone(),
                url: url.clone(),
            });
        }
        app.overlay = Overlay::Cmdline {
            prompt: ':',
            input: String::new(),
            cursor: 0,
        };
        app.status =
            "摘录已暂存 — :w 存默认笔记, :w PATH, :clip 选笔记, Esc 恢复编辑".into();
        return Ok(());
    }

    if let Overlay::ClipEdit { buf, .. } = &mut app.overlay {
        let outcome = vim::handle_key(buf, key);
        if outcome == KeyOutcome::Quit {
            app.overlay = Overlay::None;
            app.clip_draft = None;
            app.status = "已取消摘录".into();
        }
    }
    Ok(())
}

// ---------- confirm ----------

fn handle_confirm(app: &mut App, key: KeyEvent) -> Result<()> {
    let action = match &app.overlay {
        Overlay::Confirm { action, .. } => action.clone(),
        _ => return Ok(()),
    };
    match key.code {
        KeyCode::Char('y') | KeyCode::Char('Y') => {
            app.overlay = Overlay::None;
            match action {
                ConfirmAction::Unsubscribe(id) => {
                    app.db.remove_feed(id)?;
                    app.reload_feeds()?;
                    app.status = "已退订".into();
                }
                ConfirmAction::Quit => {
                    app.should_quit = true;
                }
            }
        }
        KeyCode::Char('n') | KeyCode::Char('N') | KeyCode::Esc => {
            app.overlay = Overlay::None;
        }
        _ => {}
    }
    Ok(())
}
