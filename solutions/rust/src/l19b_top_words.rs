use std::cmp::Reverse;
use std::collections::HashMap;

pub fn top_words(text: &str, k: i64) -> Vec<String> {
    let mut counts: HashMap<String, usize> = HashMap::new();
    for word in text.split_whitespace() {
        *counts.entry(word.to_lowercase()).or_insert(0) += 1;
    }
    let mut ranked: Vec<_> = counts.into_iter().map(|(word, n)| (Reverse(n), word)).collect();
    ranked.sort();
    ranked.into_iter().take(k as usize).map(|(_, word)| word).collect()
}

#[test]
fn l19b() {
    assert_eq!(top_words("the cat the dog", 2), vec!["the".to_string(), "cat".to_string()]);
    assert_eq!(top_words("b a", 2), vec!["a".to_string(), "b".to_string()]);
    assert_eq!(top_words("The the  THE end", 1), vec!["the".to_string()]);
    assert_eq!(top_words("one", 5), vec!["one".to_string()]);
    assert_eq!(top_words("", 3), Vec::<String>::new());
    assert_eq!(top_words("x  y  x", 3), vec!["x".to_string(), "y".to_string()]);
}
