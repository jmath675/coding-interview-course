pub fn fewest_cuts(s: &str) -> i64 {
    todo!()
}

#[test]
fn l13b() {
    assert_eq!(fewest_cuts("aab"), 1);
    assert_eq!(fewest_cuts("abccba"), 0);
    assert_eq!(fewest_cuts("abcd"), 3);
    assert_eq!(fewest_cuts(""), 0);
    assert_eq!(fewest_cuts("noonabbad"), 2);
}
