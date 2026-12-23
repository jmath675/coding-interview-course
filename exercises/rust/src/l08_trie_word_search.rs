pub fn find_words(board: &[&str], words: &[&str]) -> Vec<String> {
    todo!()
}

#[test]
fn l08() {
    let board = ["oaan", "etae", "ihkr", "iflv"];
    assert_eq!(find_words(&board, &["oath", "pea", "eat", "rain"]), ["eat", "oath"]);
    assert!(find_words(&["ab", "cd"], &["abcb"]).is_empty());
    assert_eq!(find_words(&["aa"], &["a", "aa", "aaa"]), ["a", "aa"]);
    assert!(find_words(&[], &["a"]).is_empty());
}
