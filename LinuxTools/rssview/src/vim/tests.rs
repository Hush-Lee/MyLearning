use crate::vim::buffer::{Mode, VimBuf};
use crate::vim::{handle_key, key, KeyOutcome};
use crossterm::event::KeyCode;

fn seq(buf: &mut VimBuf, keys: &[KeyCode]) -> KeyOutcome {
    let mut last = KeyOutcome::Handled;
    for k in keys {
        last = handle_key(buf, key(*k));
    }
    last
}

#[test]
fn basic_motions() {
    let mut b = VimBuf::from_text("hello world\nsecond line\nthird");
    seq(&mut b, &[KeyCode::Char('j')]);
    assert_eq!(b.cursor.line, 1);
    seq(&mut b, &[KeyCode::Char('G')]);
    assert_eq!(b.cursor.line, 2);
    seq(&mut b, &[KeyCode::Char('g'), KeyCode::Char('g')]);
    assert_eq!(b.cursor.line, 0);
    seq(&mut b, &[KeyCode::Char('$')]);
    assert_eq!(b.cursor.col, "hello world".len() - 1);
    seq(&mut b, &[KeyCode::Char('0')]);
    assert_eq!(b.cursor.col, 0);
}

#[test]
fn count_motions() {
    let mut b = VimBuf::from_text("a\nb\nc\nd\ne");
    seq(&mut b, &[KeyCode::Char('3'), KeyCode::Char('j')]);
    assert_eq!(b.cursor.line, 3);
}

#[test]
fn visual_yank_line() {
    let mut b = VimBuf::from_text("alpha\nbeta\ngamma");
    let out = seq(
        &mut b,
        &[
            KeyCode::Char('V'),
            KeyCode::Char('j'),
            KeyCode::Char('y'),
        ],
    );
    match out {
        KeyOutcome::Yank(s) => assert!(s.contains("alpha") && s.contains("beta"), "got {s}"),
        other => panic!("expected Yank, got {other:?}"),
    }
    assert_eq!(b.mode, Mode::Normal);
}

#[test]
fn visual_char_yank() {
    let mut b = VimBuf::from_text("hello");
    let out = seq(
        &mut b,
        &[
            KeyCode::Char('v'),
            KeyCode::Char('l'),
            KeyCode::Char('l'),
            KeyCode::Char('y'),
        ],
    );
    match out {
        KeyOutcome::Yank(s) => assert_eq!(s, "hel"),
        other => panic!("expected Yank, got {other:?}"),
    }
}

#[test]
fn delete_word() {
    let mut b = VimBuf::from_text("hello world");
    seq(&mut b, &[KeyCode::Char('d'), KeyCode::Char('w')]);
    assert_eq!(b.text(), "world");
}

#[test]
fn delete_line() {
    let mut b = VimBuf::from_text("one\ntwo\nthree");
    seq(&mut b, &[KeyCode::Char('d'), KeyCode::Char('d')]);
    assert_eq!(b.text(), "two\nthree");
}

#[test]
fn insert_and_esc() {
    let mut b = VimBuf::from_text("hi");
    seq(&mut b, &[KeyCode::Char('A')]);
    assert_eq!(b.mode, Mode::Insert);
    seq(&mut b, &[KeyCode::Char('!')]);
    assert_eq!(b.text(), "hi!");
    seq(&mut b, &[KeyCode::Esc]);
    assert_eq!(b.mode, Mode::Normal);
}

#[test]
fn put_after_yank() {
    let mut b = VimBuf::from_text("abc");
    seq(&mut b, &[KeyCode::Char('v'), KeyCode::Char('y')]); // yank "a"
    seq(&mut b, &[KeyCode::Char('p')]);
    assert_eq!(b.text(), "aabc");
}

#[test]
fn readonly_rejects_insert() {
    let mut b = VimBuf::from_text("abc");
    b.readonly = true;
    let out = seq(&mut b, &[KeyCode::Char('i')]);
    assert_eq!(out, KeyOutcome::Unhandled);
    assert_eq!(b.mode, Mode::Normal);
}

#[test]
fn cjk_yank() {
    let mut b = VimBuf::from_text("中文测试");
    let out = seq(
        &mut b,
        &[
            KeyCode::Char('v'),
            KeyCode::Char('l'),
            KeyCode::Char('y'),
        ],
    );
    match out {
        KeyOutcome::Yank(s) => assert_eq!(s, "中文"),
        other => panic!("expected Yank, got {other:?}"),
    }
}

#[test]
fn undo_restores() {
    let mut b = VimBuf::from_text("keep");
    seq(&mut b, &[KeyCode::Char('x')]);
    assert_eq!(b.text(), "eep");
    seq(&mut b, &[KeyCode::Char('u')]);
    assert_eq!(b.text(), "keep");
}

#[test]
fn open_cmdline() {
    let mut b = VimBuf::from_text("x");
    let out = seq(&mut b, &[KeyCode::Char(':')]);
    assert_eq!(out, KeyOutcome::OpenCmdline(':'));
}
