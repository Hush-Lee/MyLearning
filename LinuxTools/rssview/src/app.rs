use anyhow::Result;
use crossterm::event::{self, Event, KeyEventKind};
use crossterm::execute;
use crossterm::terminal::{
    disable_raw_mode, enable_raw_mode, EnterAlternateScreen, LeaveAlternateScreen,
};
use ratatui::backend::CrosstermBackend;
use ratatui::Terminal;
use std::io::Stdout;
use std::time::Duration;

use crate::clip;
use crate::config::Config;
use crate::db::{Db, Feed, Item};
use crate::feed;
use crate::html_text;
use crate::translate;
use crate::vim::VimBuf;
use crate::ui as ui_root;

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Focus {
    Feeds,
    Items,
    Reader,
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub enum PickerMode {
    SaveClip { clip_text: String, title: String, url: String },
    NewNote,
}

#[derive(Debug, Clone)]
pub enum Overlay {
    None,
    Cmdline { prompt: char, input: String, cursor: usize },
    Picker { query: String, selected: usize, candidates: Vec<String>, mode: PickerMode },
    Translate { text: String, scroll: usize },
    Help,
    ClipEdit { buf: VimBuf, title: String, url: String },
    Confirm { msg: String, action: ConfirmAction },
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub enum ConfirmAction {
    Unsubscribe(i64),
    Quit,
}

pub struct App {
    pub cfg: Config,
    pub db: Db,
    pub focus: Focus,
    pub feeds: Vec<Feed>,
    pub feed_idx: usize,
    pub items: Vec<Item>,
    pub item_idx: usize,
    pub unread_only: bool,
    pub current_item: Option<Item>,
    pub reader_text: String,
    pub reader_buf: VimBuf,
    pub overlay: Overlay,
    pub status: String,
    pub should_quit: bool,
    /// In-flight clip (selected text + source meta) while editing / choosing target.
    pub clip_draft: Option<ClipDraft>,
}

#[derive(Debug, Clone)]
pub struct ClipDraft {
    pub text: String,
    pub title: String,
    pub url: String,
}

impl App {
    pub fn new(cfg: Config, db: Db) -> Result<Self> {
        let mut app = Self {
            cfg,
            db,
            focus: Focus::Feeds,
            feeds: Vec::new(),
            feed_idx: 0,
            items: Vec::new(),
            item_idx: 0,
            unread_only: false,
            current_item: None,
            reader_text: String::new(),
            reader_buf: VimBuf::new(),
            overlay: Overlay::None,
            status: "就绪 — ? 查看帮助  :subscribe <url> 添加订阅".into(),
            should_quit: false,
            clip_draft: None,
        };
        app.reader_buf.readonly = true;
        app.reload_feeds()?;
        Ok(app)
    }

    pub fn reload_feeds(&mut self) -> Result<()> {
        self.feeds = self.db.list_feeds()?;
        if self.feed_idx >= self.feeds.len() {
            self.feed_idx = self.feeds.len().saturating_sub(1);
        }
        self.reload_items()?;
        Ok(())
    }

    pub fn reload_items(&mut self) -> Result<()> {
        self.items = match self.feeds.get(self.feed_idx) {
            Some(f) => self.db.list_items(f.id, self.unread_only)?,
            None => Vec::new(),
        };
        if self.item_idx >= self.items.len() {
            self.item_idx = self.items.len().saturating_sub(1);
        }
        Ok(())
    }

    pub fn current_feed(&self) -> Option<&Feed> {
        self.feeds.get(self.feed_idx)
    }

    pub fn open_item(&mut self) -> Result<()> {
        let item = self.items.get(self.item_idx).cloned();
        match item {
            Some(item) => {
                let html = if !item.content_html.is_empty() {
                    &item.content_html
                } else {
                    &item.summary_html
                };
                self.reader_text = html_text::html_to_display(html);
                self.reader_buf.set_text(&self.reader_text);
                self.reader_buf.readonly = true;
                self.db.set_read(item.id, true)?;
                if let Some(it) = self.items.get_mut(self.item_idx) {
                    it.is_read = true;
                }
                self.current_item = Some(item);
                self.focus = Focus::Reader;
                self.status = "已打开".into();
            }
            None => self.status = "没有条目".into(),
        }
        Ok(())
    }

    pub fn refresh_all(&mut self) -> Result<()> {
        let feeds = self.feeds.clone();
        let mut errors = 0;
        for f in &feeds {
            match self.refresh_one(f.id, &f.url) {
                Ok(()) => {}
                Err(e) => {
                    errors += 1;
                    let _ = self.db.set_feed_meta(
                        f.id,
                        &f.title,
                        &f.site_url,
                        None,
                        None,
                        &feed::now_rfc3339(),
                        Some(&format!("{e:#}")),
                    );
                }
            }
        }
        self.reload_feeds()?;
        self.status = if errors == 0 {
            format!("已刷新 {} 个源", feeds.len())
        } else {
            format!("已刷新，{} 个源失败", errors)
        };
        Ok(())
    }

    fn refresh_one(&mut self, feed_id: i64, url: &str) -> Result<()> {
        let (etag, lm) = self.db.get_feed_meta(feed_id)?;
        match feed::fetch_feed(url, etag.as_deref(), lm.as_deref())? {
            None => {
                self.status = "未修改".into();
                Ok(())
            }
            Some(f) => {
                let now = feed::now_rfc3339();
                for e in &f.entries {
                    self.db.upsert_item(
                        feed_id,
                        &e.guid,
                        &e.title,
                        &e.link,
                        &e.author,
                        &e.summary_html,
                        &e.content_html,
                        e.published_at.as_deref(),
                        &now,
                    )?;
                }
                self.db.set_feed_meta(
                    feed_id,
                    if f.title.is_empty() { url } else { &f.title },
                    &f.site_url,
                    f.etag.as_deref(),
                    f.last_modified.as_deref(),
                    &now,
                    None,
                )?;
                Ok(())
            }
        }
    }

    pub fn subscribe(&mut self, url: &str) -> Result<()> {
        let url = url.trim();
        if url.is_empty() {
            anyhow::bail!("URL 为空");
        }
        let id = self.db.add_feed(url, url, "")?;
        self.refresh_one(id, url)?;
        // get title from refreshed meta
        self.reload_feeds()?;
        self.status = format!("已订阅 {url}");
        Ok(())
    }

    pub fn unsubscribe_current(&mut self) -> Result<()> {
        if let Some(f) = self.current_feed() {
            let id = f.id;
            let name = if f.title.is_empty() { f.url.clone() } else { f.title.clone() };
            self.overlay = Overlay::Confirm {
                msg: format!("退订「{name}」？"),
                action: ConfirmAction::Unsubscribe(id),
            };
        }
        Ok(())
    }

    pub fn clip_selection(&mut self) {
        // gather selection text + metadata
        let text = self.reader_buf.selection_text();
        if text.trim().is_empty() {
            self.status = "没有选中文字".into();
            return;
        }
        let (title, url) = match &self.current_item {
            Some(it) => (
                it.title.clone(),
                if it.link.is_empty() {
                    self.current_feed()
                        .map(|f| f.site_url.clone())
                        .unwrap_or_default()
                } else {
                    it.link.clone()
                },
            ),
            None => (String::new(), String::new()),
        };
        // load into clip editor for optional tweaks
        let mut buf = VimBuf::from_text(&text);
        buf.readonly = false;
        buf.mode = crate::vim::Mode::Normal;
        self.clip_draft = Some(ClipDraft {
            text: text.clone(),
            title: title.clone(),
            url: url.clone(),
        });
        self.overlay = Overlay::ClipEdit { buf, title, url };
        self.status = "摘录编辑 — 可修改后 :w 保存，Esc 取消".into();
    }

    pub fn save_clip_text(&mut self, text: &str, title: &str, url: &str) -> Result<()> {
        // resolve to default note
        let path = self.cfg.resolve_note(&self.cfg.default_note);
        let id = clip::append_clip(&path, text, title, url)?;
        let name = path
            .file_name()
            .map(|s| s.to_string_lossy().to_string())
            .unwrap_or_default();
        self.status = format!("已保存到 {name} [^{id}]");
        Ok(())
    }

    pub fn save_clip_to(&mut self, rel: &str, text: &str, title: &str, url: &str) -> Result<()> {
        let path = self.cfg.resolve_note(rel);
        let id = clip::append_clip(&path, text, title, url)?;
        let name = path
            .file_name()
            .map(|s| s.to_string_lossy().to_string())
            .unwrap_or_default();
        self.status = format!("已保存到 {name} [^{id}]");
        Ok(())
    }

    pub fn open_picker_for_clip(&mut self, text: String, title: String, url: String) -> Result<()> {
        let mut candidates = Vec::new();
        candidates.push(self.cfg.default_note.trim_end_matches(".md").to_string());
        let mut notes = clip::list_notes(&self.cfg.vault_path)?;
        notes.retain(|n| n != self.cfg.default_note.trim_end_matches(".md"));
        candidates.extend(notes);
        self.overlay = Overlay::Picker {
            query: String::new(),
            selected: 0,
            candidates,
            mode: PickerMode::SaveClip { clip_text: text, title, url },
        };
        Ok(())
    }

    pub fn run_translate(&mut self) {
        let text = if self.reader_buf.selection().is_some() {
            self.reader_buf.selection_text()
        } else {
            self.reader_buf.line_str(self.reader_buf.cursor.line)
        };
        if text.trim().is_empty() {
            self.status = "没有选中文字".into();
            return;
        }
        self.status = "翻译中…".into();
        match translate::translate(&text, &self.cfg.translate) {
            Ok(out) => {
                self.overlay = Overlay::Translate { text: out, scroll: 0 };
                self.status = "译文（Esc 关闭）".into();
            }
            Err(e) => {
                self.status = format!("{e}");
            }
        }
    }

    pub fn open_current_link(&mut self) {
        let url = self
            .current_item
            .as_ref()
            .map(|i| i.link.clone())
            .unwrap_or_default();
        if url.is_empty() {
            self.status = "当前条目没有链接".into();
            return;
        }
        let _ = std::process::Command::new("xdg-open")
            .arg(&url)
            .stdout(std::process::Stdio::null())
            .stderr(std::process::Stdio::null())
            .spawn();
        self.status = format!("已用浏览器打开 {url}");
    }
}

pub fn run_tui(cfg: Config, db: Db) -> Result<()> {
    enable_raw_mode()?;
    let mut stdout = std::io::stdout();
    execute!(stdout, EnterAlternateScreen)?;
    let backend = CrosstermBackend::new(stdout);
    let mut terminal = Terminal::new(backend)?;

    let mut app = match App::new(cfg, db) {
        Ok(a) => a,
        Err(e) => {
            disable_raw_mode()?;
            execute!(terminal.backend_mut(), LeaveAlternateScreen)?;
            return Err(e);
        }
    };

    let res = event_loop(&mut terminal, &mut app);

    disable_raw_mode()?;
    execute!(terminal.backend_mut(), LeaveAlternateScreen)?;
    terminal.show_cursor()?;
    res
}

fn event_loop(terminal: &mut Terminal<CrosstermBackend<Stdout>>, app: &mut App) -> Result<()> {
    loop {
        terminal.draw(|f| ui_root::draw(f, app))?;
        if app.should_quit {
            return Ok(());
        }
        if event::poll(Duration::from_millis(200))? {
            match event::read()? {
                Event::Key(k) if k.kind == KeyEventKind::Press || k.kind == KeyEventKind::Repeat => {
                    crate::event::handle_key(app, k)?;
                }
                Event::Resize(_, _) => {}
                _ => {}
            }
        }
    }
}
