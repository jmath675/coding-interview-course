pub fn balanced(text: &str) -> bool {
    let mut expected = Vec::new(); // the closers we are waiting for
    for ch in text.chars() {
        match ch {
            '(' => expected.push(')'),
            '[' => expected.push(']'),
            '{' => expected.push('}'),
            ')' | ']' | '}' if expected.pop() != Some(ch) => return false,
            _ => {}
        }
    }
    expected.is_empty()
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
