pub fn matches(text: &str, pattern: &str) -> bool {
    todo!()
}

#[test]
fn l14b() {
    assert_eq!(matches("adceb", "*a*b"), true);
    assert_eq!(matches("cb", "?a"), false);
    assert_eq!(matches("", "*"), true);
    assert_eq!(matches("", "?"), false);
    assert_eq!(matches("acdcb", "a*c?b"), false);
    assert_eq!(matches("aa", "a"), false);
}
