pub fn matches(text: &str, pattern: &str) -> bool {
    let pattern = pattern.as_bytes();
    let n = pattern.len();
    let mut row = vec![false; n + 1]; // row[j]: "" against pattern[..j]
    row[0] = true;
    for j in 1..=n {
        row[j] = row[j - 1] && pattern[j - 1] == b'*';
    }
    for ch in text.bytes() {
        let mut next = vec![false; n + 1];
        for j in 1..=n {
            next[j] = match pattern[j - 1] {
                b'*' => next[j - 1] || row[j],
                p => row[j - 1] && (p == b'?' || p == ch),
            };
        }
        row = next;
    }
    row[n]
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
