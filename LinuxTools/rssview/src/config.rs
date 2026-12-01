use anyhow::{Context, Result};
use serde::{Deserialize, Serialize};
use std::fs;
use std::path::{Path, PathBuf};

#[derive(Debug, Clone, Serialize, Deserialize)]
#[serde(default)]
pub struct Config {
    pub vault_path: PathBuf,
    pub default_note: String,
    pub refresh_on_start: bool,
    pub translate: TranslateConfig,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
#[serde(default)]
pub struct TranslateConfig {
    pub binary: String,
    pub args: Vec<String>,
    /// "stdin" or "argv"
    pub pass_text_via: String,
    pub timeout_ms: u64,
}

impl Default for TranslateConfig {
    fn default() -> Self {
        Self {
            binary: "trans".into(),
            args: vec!["-b".into(), ":zh".into(), "-no-ansi".into()],
            pass_text_via: "stdin".into(),
            timeout_ms: 15_000,
        }
    }
}

impl Default for Config {
    fn default() -> Self {
        Self {
            vault_path: default_vault_path(),
            default_note: "RSS-Inbox.md".into(),
            refresh_on_start: false,
            translate: TranslateConfig::default(),
        }
    }
}

pub fn xdg_config_home() -> PathBuf {
    if let Ok(p) = std::env::var("XDG_CONFIG_HOME") {
        if !p.is_empty() {
            return PathBuf::from(p);
        }
    }
    home_dir().join(".config")
}

pub fn xdg_data_home() -> PathBuf {
    if let Ok(p) = std::env::var("XDG_DATA_HOME") {
        if !p.is_empty() {
            return PathBuf::from(p);
        }
    }
    home_dir().join(".local/share")
}

fn home_dir() -> PathBuf {
    std::env::var("HOME")
        .map(PathBuf::from)
        .unwrap_or_else(|_| PathBuf::from("/tmp"))
}

fn default_vault_path() -> PathBuf {
    home_dir().join("Documents/ObsidianVault")
}

pub fn config_path() -> PathBuf {
    xdg_config_home().join("rssview").join("config.toml")
}

pub fn db_path() -> PathBuf {
    xdg_data_home().join("rssview").join("rssview.db")
}

impl Config {
    pub fn load() -> Result<Self> {
        let path = config_path();
        if !path.exists() {
            let cfg = Config::default();
            if let Some(parent) = path.parent() {
                fs::create_dir_all(parent)
                    .with_context(|| format!("create config dir {}", parent.display()))?;
            }
            let text = toml::to_string_pretty(&cfg)?;
            fs::write(&path, text).with_context(|| format!("write {}", path.display()))?;
            return Ok(cfg);
        }
        let text = fs::read_to_string(&path).with_context(|| format!("read {}", path.display()))?;
        let cfg: Config = toml::from_str(&text)
            .with_context(|| format!("parse {}", path.display()))?;
        Ok(cfg)
    }

    pub fn resolve_note(&self, rel: &str) -> PathBuf {
        let rel = rel.trim();
        let rel = rel.strip_suffix(".md").unwrap_or(rel);
        let mut p = self.vault_path.clone();
        for part in rel.split('/') {
            if part.is_empty() || part == "." || part == ".." {
                continue;
            }
            p.push(part);
        }
        p.set_extension("md");
        p
    }

    pub fn is_in_vault(&self, path: &Path) -> bool {
        path.starts_with(&self.vault_path)
    }
}
