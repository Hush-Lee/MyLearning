pub mod buffer;
pub mod motion;
pub mod ops;
pub mod register;

#[cfg(test)]
mod tests;

pub use buffer::{Mode, VimBuf};

use crossterm::event::{KeyCode, KeyEvent, KeyModifiers};

#[derive(Debug, Clone, PartialEq, Eq)]
pub enum KeyOutcome {
    Handled,
    Pending,
    Yank(String),
    Delete,
    OpenCmdline(char),
    Quit,
    Unhandled,
}

/// Dispatch a key to the buffer. Returns the outcome for the app layer.
pub fn handle_key(buf: &mut VimBuf, key: KeyEvent) -> KeyOutcome {
    // Insert mode: direct editing
    if buf.mode == Mode::Insert {
        return ops::handle_insert(buf, key);
    }

    // Cmdline / search are owned by the app, not here.
    // Normal / Visual dispatch with operator-pending support.
    ops::handle_normal_or_visual(buf, key)
}

/// Build a KeyEvent for tests / synthetic input.
pub fn key(code: KeyCode) -> KeyEvent {
    KeyEvent::new(code, KeyModifiers::NONE)
}

pub fn ctrl(code: KeyCode) -> KeyEvent {
    KeyEvent::new(code, KeyModifiers::CONTROL)
}
