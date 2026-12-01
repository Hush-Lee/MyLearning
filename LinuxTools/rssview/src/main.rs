use anyhow::Result;
use std::process::exit;

mod app;
mod clip;
mod config;
mod db;
mod event;
mod feed;
mod fuzzy;
mod html_text;
mod opml;
mod translate;
mod vim;
mod ui;

fn main() {
    if let Err(e) = run() {
        eprintln!("rssview: {e:#}");
        exit(1);
    }
}

fn run() -> Result<()> {
    let args: Vec<String> = std::env::args().skip(1).collect();
    match args.first().map(|s| s.as_str()) {
        Some("import-opml") => {
            let path = args
                .get(1)
                .ok_or_else(|| anyhow::anyhow!("usage: rssview import-opml <path>"))?;
            let db = db::Db::open(&config::db_path())?;
            let feeds = opml::parse_opml(std::path::Path::new(path))?;
            let mut n = 0;
            for (title, url) in &feeds {
                db.add_feed(url, title, "")?;
                n += 1;
                println!("+ {title} <{url}>");
            }
            println!("imported {n} feed(s) into {}", config::db_path().display());
            Ok(())
        }
        Some("refresh") => {
            let db = db::Db::open(&config::db_path())?;
            let feeds = db.list_feeds()?;
            let mut ok = 0;
            let mut fail = 0;
            for f in &feeds {
                let (etag, lm) = db.get_feed_meta(f.id)?;
                match feed::fetch_feed(&f.url, etag.as_deref(), lm.as_deref()) {
                    Ok(None) => {
                        println!("  = {}", f.url);
                        ok += 1;
                    }
                    Ok(Some(parsed)) => {
                        let now = feed::now_rfc3339();
                        for e in &parsed.entries {
                            db.upsert_item(
                                f.id,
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
                        let title = if parsed.title.is_empty() {
                            f.title.clone()
                        } else {
                            parsed.title.clone()
                        };
                        db.set_feed_meta(
                            f.id,
                            &title,
                            &parsed.site_url,
                            parsed.etag.as_deref(),
                            parsed.last_modified.as_deref(),
                            &now,
                            None,
                        )?;
                        println!("  + {title} ({} entries)", parsed.entries.len());
                        ok += 1;
                    }
                    Err(e) => {
                        let _ = db.set_feed_meta(
                            f.id,
                            &f.title,
                            &f.site_url,
                            None,
                            None,
                            &feed::now_rfc3339(),
                            Some(&format!("{e:#}")),
                        );
                        println!("  ! {} — {e:#}", f.url);
                        fail += 1;
                    }
                }
            }
            println!("refreshed {ok} ok, {fail} failed");
            Ok(())
        }
        Some("--help") | Some("-h") | Some("help") => {
            println!(
                "rssview — local RSS TUI reader\n\n\
                 usage:\n  rssview                 start TUI\n  \
                 rssview import-opml <path>  import OPML subscriptions\n  \
                 rssview refresh             fetch all feeds (headless)\n\n\
                 config: ~/.config/rssview/config.toml\n  \
                 db:     ~/.local/share/rssview/rssview.db"
            );
            Ok(())
        }
        Some(other) => {
            anyhow::bail!("unknown argument: {other} (try --help)")
        }
        None => {
            let cfg = config::Config::load()?;
            let db = db::Db::open(&config::db_path())?;
            app::run_tui(cfg, db)
        }
    }
}
