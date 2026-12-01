//! Run translate-shell (`trans`) on selected text.

use anyhow::Result;
use std::io::Write;
use std::process::{Command, Stdio};
use thiserror::Error;

use crate::config::TranslateConfig;

#[derive(Debug, Error)]
pub enum TranslateError {
    #[error("找不到翻译程序 `{0}`，请安装 translate-shell 或修改 config.toml")]
    BinaryNotFound(String),
    #[error("翻译进程启动失败: {0}")]
    Spawn(#[source] std::io::Error),
    #[error("翻译超时（{0}ms）")]
    Timeout(u64),
    #[error("翻译失败: {0}")]
    Failed(String),
}

pub fn translate(text: &str, cfg: &TranslateConfig) -> Result<String, TranslateError> {
    let mut cmd = Command::new(&cfg.binary);
    cmd.args(&cfg.args);
    cmd.stdout(Stdio::piped()).stderr(Stdio::piped());

    let use_stdin = cfg.pass_text_via != "argv";
    if use_stdin {
        cmd.stdin(Stdio::piped());
    } else {
        cmd.arg(text);
    }

    let mut child = cmd.spawn().map_err(|e| {
        if e.kind() == std::io::ErrorKind::NotFound {
            TranslateError::BinaryNotFound(cfg.binary.clone())
        } else {
            TranslateError::Spawn(e)
        }
    })?;

    if use_stdin {
        if let Some(mut stdin) = child.stdin.take() {
            let _ = stdin.write_all(text.as_bytes());
            let _ = stdin.flush();
            drop(stdin);
        }
    }

    // wait with timeout via polling
    let timeout = std::time::Duration::from_millis(cfg.timeout_ms);
    let start = std::time::Instant::now();
    loop {
        match child.try_wait() {
            Ok(Some(_)) => break,
            Ok(None) => {
                if start.elapsed() > timeout {
                    let _ = child.kill();
                    let _ = child.wait();
                    return Err(TranslateError::Timeout(cfg.timeout_ms));
                }
                std::thread::sleep(std::time::Duration::from_millis(30));
            }
            Err(e) => return Err(TranslateError::Spawn(e)),
        }
    }

    let output = child.wait_with_output().map_err(TranslateError::Spawn)?;
    if !output.status.success() {
        let err = String::from_utf8_lossy(&output.stderr);
        let err = err.trim();
        return Err(TranslateError::Failed(if err.is_empty() {
            format!("exit {:?}", output.status.code())
        } else {
            err.to_string()
        }));
    }

    let mut text = String::from_utf8_lossy(&output.stdout).to_string();
    // strip any residual ANSI
    text = strip_ansi(&text);
    Ok(text.trim().to_string())
}

pub fn strip_ansi(s: &str) -> String {
    let mut out = String::with_capacity(s.len());
    let mut chars = s.chars().peekable();
    while let Some(c) = chars.next() {
        if c == '\x1b' {
            // skip CSI ... final byte
            if chars.peek() == Some(&'[') {
                chars.next();
                for c2 in chars.by_ref() {
                    if c2.is_ascii_alphabetic() {
                        break;
                    }
                }
            } else if chars.peek() == Some(&']') {
                // OSC
                for c2 in chars.by_ref() {
                    if c2 == '\x07' {
                        break;
                    }
                }
            }
            continue;
        }
        out.push(c);
    }
    out
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn strip_ansi_codes() {
        assert_eq!(strip_ansi("\x1b[31mred\x1b[0m"), "red");
    }

    #[test]
    fn missing_binary() {
        let cfg = TranslateConfig {
            binary: "definitely-not-a-real-binary-xyz".into(),
            args: vec![],
            pass_text_via: "stdin".into(),
            timeout_ms: 1000,
        };
        let err = translate("hi", &cfg).unwrap_err();
        assert!(matches!(err, TranslateError::BinaryNotFound(_)));
    }
}
