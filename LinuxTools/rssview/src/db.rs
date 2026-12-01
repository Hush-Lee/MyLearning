use anyhow::{Context, Result};
use rusqlite::{params, Connection, OptionalExtension};
use std::path::Path;

pub struct Db {
    pub conn: Connection,
}

#[derive(Debug, Clone)]
pub struct Feed {
    pub id: i64,
    pub url: String,
    pub title: String,
    pub site_url: String,
    pub tags: String,
}

#[derive(Debug, Clone)]
pub struct Item {
    pub id: i64,
    pub feed_id: i64,
    pub guid: String,
    pub title: String,
    pub link: String,
    pub author: String,
    pub summary_html: String,
    pub content_html: String,
    pub published_at: Option<String>,
    pub is_read: bool,
}

const SCHEMA: &str = r#"
PRAGMA journal_mode = WAL;
PRAGMA foreign_keys = ON;

CREATE TABLE IF NOT EXISTS schema_version (version INTEGER NOT NULL);

CREATE TABLE IF NOT EXISTS feeds (
  id               INTEGER PRIMARY KEY,
  url              TEXT    NOT NULL UNIQUE,
  title            TEXT    NOT NULL DEFAULT '',
  site_url         TEXT    NOT NULL DEFAULT '',
  tags             TEXT    NOT NULL DEFAULT '',
  etag             TEXT,
  last_modified    TEXT,
  last_fetched_at  TEXT,
  last_error       TEXT
);

CREATE TABLE IF NOT EXISTS items (
  id            INTEGER PRIMARY KEY,
  feed_id       INTEGER NOT NULL REFERENCES feeds(id) ON DELETE CASCADE,
  guid          TEXT    NOT NULL,
  title         TEXT    NOT NULL DEFAULT '',
  link          TEXT    NOT NULL DEFAULT '',
  author        TEXT    NOT NULL DEFAULT '',
  summary_html  TEXT    NOT NULL DEFAULT '',
  content_html  TEXT    NOT NULL DEFAULT '',
  published_at  TEXT,
  fetched_at    TEXT    NOT NULL,
  is_read       INTEGER NOT NULL DEFAULT 0,
  UNIQUE (feed_id, guid)
);

CREATE INDEX IF NOT EXISTS idx_items_feed_published
  ON items(feed_id, published_at DESC);
CREATE INDEX IF NOT EXISTS idx_items_unread
  ON items(feed_id, is_read);
"#;

impl Db {
    pub fn open(path: &Path) -> Result<Self> {
        if let Some(parent) = path.parent() {
            std::fs::create_dir_all(parent)
                .with_context(|| format!("create db dir {}", parent.display()))?;
        }
        let conn = Connection::open(path).with_context(|| format!("open {}", path.display()))?;
        let db = Self { conn };
        db.migrate()?;
        Ok(db)
    }

    pub fn open_memory() -> Result<Self> {
        let conn = Connection::open_in_memory()?;
        let db = Self { conn };
        db.migrate()?;
        Ok(db)
    }

    fn migrate(&self) -> Result<()> {
        self.conn.execute_batch(SCHEMA)?;
        let ver: Option<i64> = self
            .conn
            .query_row("SELECT version FROM schema_version LIMIT 1", [], |r| r.get(0))
            .optional()?;
        if ver.is_none() {
            self.conn
                .execute("INSERT INTO schema_version (version) VALUES (1)", [])?;
        }
        Ok(())
    }

    // ---- feeds ----

    pub fn add_feed(&self, url: &str, title: &str, site_url: &str) -> Result<i64> {
        self.conn.execute(
            "INSERT INTO feeds (url, title, site_url) VALUES (?1, ?2, ?3)
             ON CONFLICT(url) DO UPDATE SET title=excluded.title, site_url=excluded.site_url",
            params![url, title, site_url],
        )?;
        let id: i64 = self
            .conn
            .query_row("SELECT id FROM feeds WHERE url=?1", params![url], |r| r.get(0))?;
        Ok(id)
    }

    pub fn remove_feed(&self, id: i64) -> Result<()> {
        self.conn
            .execute("DELETE FROM feeds WHERE id=?1", params![id])?;
        Ok(())
    }

    pub fn list_feeds(&self) -> Result<Vec<Feed>> {
        let mut stmt = self.conn.prepare(
            "SELECT id, url, title, site_url, tags FROM feeds ORDER BY title COLLATE NOCASE, url",
        )?;
        let rows = stmt.query_map([], |r| {
            Ok(Feed {
                id: r.get(0)?,
                url: r.get(1)?,
                title: r.get(2)?,
                site_url: r.get(3)?,
                tags: r.get(4)?,
            })
        })?;
        Ok(rows.collect::<std::result::Result<Vec<_>, _>>()?)
    }

    pub fn set_feed_meta(
        &self,
        id: i64,
        title: &str,
        site_url: &str,
        etag: Option<&str>,
        last_modified: Option<&str>,
        last_fetched_at: &str,
        last_error: Option<&str>,
    ) -> Result<()> {
        self.conn.execute(
            "UPDATE feeds SET title=?2, site_url=?3, etag=?4, last_modified=?5,
             last_fetched_at=?6, last_error=?7 WHERE id=?1",
            params![id, title, site_url, etag, last_modified, last_fetched_at, last_error],
        )?;
        Ok(())
    }

    pub fn set_feed_tags(&self, id: i64, tags: &str) -> Result<()> {
        self.conn
            .execute("UPDATE feeds SET tags=?2 WHERE id=?1", params![id, tags])?;
        Ok(())
    }

    pub fn get_feed_meta(&self, id: i64) -> Result<(Option<String>, Option<String>)> {
        let row = self
            .conn
            .query_row(
                "SELECT etag, last_modified FROM feeds WHERE id=?1",
                params![id],
                |r| Ok((r.get::<_, Option<String>>(0)?, r.get::<_, Option<String>>(1)?)),
            )
            .optional()?;
        Ok(row.unwrap_or((None, None)))
    }

    // ---- items ----

    pub fn upsert_item(
        &self,
        feed_id: i64,
        guid: &str,
        title: &str,
        link: &str,
        author: &str,
        summary_html: &str,
        content_html: &str,
        published_at: Option<&str>,
        fetched_at: &str,
    ) -> Result<()> {
        self.conn.execute(
            "INSERT INTO items (feed_id, guid, title, link, author, summary_html, content_html, published_at, fetched_at)
             VALUES (?1,?2,?3,?4,?5,?6,?7,?8,?9)
             ON CONFLICT(feed_id, guid) DO UPDATE SET
               title=excluded.title, link=excluded.link, author=excluded.author,
               summary_html=excluded.summary_html, content_html=excluded.content_html,
               published_at=COALESCE(excluded.published_at, items.published_at)",
            params![
                feed_id,
                guid,
                title,
                link,
                author,
                summary_html,
                content_html,
                published_at,
                fetched_at
            ],
        )?;
        Ok(())
    }

    pub fn list_items(&self, feed_id: i64, unread_only: bool) -> Result<Vec<Item>> {
        let sql = if unread_only {
            "SELECT id, feed_id, guid, title, link, author, summary_html, content_html, published_at, is_read
             FROM items WHERE feed_id=?1 AND is_read=0
             ORDER BY COALESCE(published_at, fetched_at) DESC"
        } else {
            "SELECT id, feed_id, guid, title, link, author, summary_html, content_html, published_at, is_read
             FROM items WHERE feed_id=?1
             ORDER BY COALESCE(published_at, fetched_at) DESC"
        };
        let mut stmt = self.conn.prepare(sql)?;
        let rows = stmt.query_map(params![feed_id], |r| {
            Ok(Item {
                id: r.get(0)?,
                feed_id: r.get(1)?,
                guid: r.get(2)?,
                title: r.get(3)?,
                link: r.get(4)?,
                author: r.get(5)?,
                summary_html: r.get(6)?,
                content_html: r.get(7)?,
                published_at: r.get(8)?,
                is_read: r.get::<_, i64>(9)? != 0,
            })
        })?;
        Ok(rows.collect::<std::result::Result<Vec<_>, _>>()?)
    }

    pub fn get_item(&self, id: i64) -> Result<Option<Item>> {
        let row = self
            .conn
            .query_row(
                "SELECT id, feed_id, guid, title, link, author, summary_html, content_html, published_at, is_read
                 FROM items WHERE id=?1",
                params![id],
                |r| {
                    Ok(Item {
                        id: r.get(0)?,
                        feed_id: r.get(1)?,
                        guid: r.get(2)?,
                        title: r.get(3)?,
                        link: r.get(4)?,
                        author: r.get(5)?,
                        summary_html: r.get(6)?,
                        content_html: r.get(7)?,
                        published_at: r.get(8)?,
                        is_read: r.get::<_, i64>(9)? != 0,
                    })
                },
            )
            .optional()?;
        Ok(row)
    }

    pub fn set_read(&self, id: i64, read: bool) -> Result<()> {
        self.conn
            .execute("UPDATE items SET is_read=?2 WHERE id=?1", params![id, read as i64])?;
        Ok(())
    }

    pub fn unread_count(&self, feed_id: i64) -> Result<i64> {
        let n: i64 = self.conn.query_row(
            "SELECT COUNT(*) FROM items WHERE feed_id=?1 AND is_read=0",
            params![feed_id],
            |r| r.get(0),
        )?;
        Ok(n)
    }
}
