pub fn top_words(text: &str, k: i64) -> Vec<String> {
    let words: Vec<&str> = text.split(' ').collect();
    let mut ranked: Vec<(usize, &str)> = Vec::new();
    for &word in &words {
        let entry = (words.iter().filter(|&&w| w == word).count(), word);
        if !ranked.contains(&entry) {
            ranked.push(entry);
        }
    }
    ranked.sort();
    ranked.reverse();
    (0..k as usize).map(|i| ranked[i].1.to_string()).collect()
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
