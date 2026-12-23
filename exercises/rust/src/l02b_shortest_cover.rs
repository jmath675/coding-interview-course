pub fn shortest_cover(s: &str, need: &str) -> i64 {
    todo!()
}

#[test]
fn l02b() {
    assert_eq!(shortest_cover("ADOBECODEBANC", "ABC"), 4);
    assert_eq!(shortest_cover("aa", "aa"), 2);
    assert_eq!(shortest_cover("a", "aa"), 0);
    assert_eq!(shortest_cover("xyz", "q"), 0);
    assert_eq!(shortest_cover("bba", "ab"), 2);
}
