pub fn complete(words: &[String], prefix: &str) -> Vec<String> {
    todo!()
}

#[test]
fn l08a() {
    assert_eq!(complete(&["car".to_string(), "cat".to_string(), "dog".to_string(), "cab".to_string(), "care".to_string()], "ca"), vec!["cab".to_string(), "car".to_string(), "care".to_string()]);
    assert_eq!(complete(&["dog".to_string()], "cat"), Vec::<String>::new());
    assert_eq!(complete(&["a".to_string(), "a".to_string(), "ab".to_string()], "a"), vec!["a".to_string(), "ab".to_string()]);
    assert_eq!(complete(&[], "x"), Vec::<String>::new());
    assert_eq!(complete(&["b".to_string(), "a".to_string()], ""), vec!["a".to_string(), "b".to_string()]);
}
