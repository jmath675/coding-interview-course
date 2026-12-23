pub fn balanced(text: &str) -> bool {
    todo!()
}

#[test]
fn l18a() {
    assert_eq!(balanced("a(b[c]{d})"), true);
    assert_eq!(balanced("(]"), false);
    assert_eq!(balanced("(("), false);
    assert_eq!(balanced(")"), false);
    assert_eq!(balanced(""), true);
    assert_eq!(balanced("([)]"), false);
}
