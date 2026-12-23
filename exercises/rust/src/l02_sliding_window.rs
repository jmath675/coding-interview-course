pub fn longest_k_distinct(s: &str, k: usize) -> usize {
    todo!()
}

#[test]
fn l02() {
    assert_eq!(longest_k_distinct("eceba", 2), 3);
    assert_eq!(longest_k_distinct("aa", 1), 2);
    assert_eq!(longest_k_distinct("abaccc", 2), 4);
    assert_eq!(longest_k_distinct("abc", 0), 0);
    assert_eq!(longest_k_distinct("", 3), 0);
}
