//! Minimal subsequence fuzzy matcher for the note picker.

/// Score how well `query` matches `target` (higher is better; None = no match).
/// Returns (score, matched char indices in target).
pub fn match_score(query: &str, target: &str) -> Option<(i64, Vec<usize>)> {
    if query.is_empty() {
        return Some((0, Vec::new()));
    }
    let q: Vec<char> = query.chars().collect();
    let t: Vec<char> = target.chars().collect();
    let mut qi = 0;
    let mut idxs = Vec::with_capacity(q.len());
    let mut score: i64 = 0;
    let mut last_match: Option<usize> = None;

    for (ti, tc) in t.iter().enumerate() {
        if qi < q.len() && char_eq(*tc, q[qi]) {
            idxs.push(ti);
            // bonus: consecutive
            if let Some(l) = last_match {
                if l + 1 == ti {
                    score += 8;
                } else {
                    score -= (ti - l - 1) as i64; // gap penalty
                }
            }
            // bonus: word start / path segment start
            if ti == 0 {
                score += 12;
            } else {
                let prev = t[ti - 1];
                if prev == '/' || prev == '-' || prev == '_' || prev == ' ' {
                    score += 10;
                }
            }
            // bonus: case exact
            if *tc == q[qi] {
                score += 2;
            }
            score += 1;
            last_match = Some(ti);
            qi += 1;
            if qi == q.len() {
                break;
            }
        }
    }
    if qi < q.len() {
        return None;
    }
    // prefer shorter targets
    score -= (t.len() as i64) / 8;
    Some((score, idxs))
}

fn char_eq(a: char, b: char) -> bool {
    a.eq_ignore_ascii_case(&b) || a == b
}

/// Filter and rank candidates by query. Returns (index, score) sorted desc.
pub fn rank<'a>(query: &str, candidates: &[String]) -> Vec<(usize, i64)> {
    let mut out: Vec<(usize, i64)> = Vec::new();
    for (i, c) in candidates.iter().enumerate() {
        if let Some((s, _)) = match_score(query, c) {
            out.push((i, s));
        }
    }
    out.sort_by(|a, b| b.1.cmp(&a.1).then(a.0.cmp(&b.0)));
    out
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn exact_matches() {
        assert!(match_score("abc", "abc").is_some());
        assert!(match_score("abc", "axbyc").is_some());
        assert!(match_score("abc", "ab").is_none());
    }

    #[test]
    fn ranking_prefers_prefix() {
        let cands = vec!["zzz-note.md".to_string(), "note.md".to_string()];
        let r = rank("note", &cands);
        assert_eq!(r[0].0, 1);
    }

    #[test]
    fn path_segment_bonus() {
        let cands = vec!["aaa/notes/x.md".to_string(), "xyznotes.md".to_string()];
        let r = rank("notes", &cands);
        assert_eq!(r[0].0, 0);
    }
}
