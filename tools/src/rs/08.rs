//@solution
use std::collections::HashMap;

#[derive(Default)]
struct Trie {
    next: HashMap<u8, Trie>,
    word: Option<String>, // set where a full word ends
}

fn walk(grid: &mut [Vec<u8>], r: usize, c: usize, parent: &mut Trie, found: &mut Vec<String>) {
    // wrapping_sub turns "row -1" into a huge index, so get() returns None
    let Some(&ch) = grid.get(r).and_then(|row| row.get(c)) else { return };
    let Some(node) = parent.next.get_mut(&ch) else { return };
    if let Some(word) = node.word.take() {
        found.push(word); // take() so we report each word once
    }
    grid[r][c] = b'#'; // choose
    walk(grid, r + 1, c, node, found);
    walk(grid, r.wrapping_sub(1), c, node, found);
    walk(grid, r, c + 1, node, found);
    walk(grid, r, c.wrapping_sub(1), node, found);
    grid[r][c] = ch; // un-choose
}

pub fn find_words(board: &[&str], words: &[&str]) -> Vec<String> {
    let mut root = Trie::default();
    for w in words {
        let mut node = &mut root;
        for b in w.bytes() {
            node = node.next.entry(b).or_default();
        }
        node.word = Some(w.to_string());
    }
    let mut grid: Vec<Vec<u8>> = board.iter().map(|row| row.bytes().collect()).collect();
    let mut found = Vec::new();
    for r in 0..grid.len() {
        for c in 0..grid[r].len() {
            walk(&mut grid, r, c, &mut root, &mut found);
        }
    }
    found.sort();
    found
}
//@stub
pub fn find_words(board: &[&str], words: &[&str]) -> Vec<String> {
    todo!()
}
//@end

#[test]
fn l08() {
    let board = ["oaan", "etae", "ihkr", "iflv"];
    assert_eq!(find_words(&board, &["oath", "pea", "eat", "rain"]), ["eat", "oath"]);
    assert!(find_words(&["ab", "cd"], &["abcb"]).is_empty());
    assert_eq!(find_words(&["aa"], &["a", "aa", "aaa"]), ["a", "aa"]);
    assert!(find_words(&[], &["a"]).is_empty());
}
