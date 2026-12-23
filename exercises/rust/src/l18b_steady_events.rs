pub fn steady_events(samples: &[String], n: i64) -> Vec<String> {
    todo!()
}

#[test]
fn l18b() {
    assert_eq!(steady_events(&["1 main".to_string(), "2 main f".to_string(), "3 main f g".to_string(), "4 main".to_string()], 2), vec!["start 2 main".to_string(), "start 3 f".to_string(), "end 4 f".to_string()]);
    assert_eq!(steady_events(&["1 main".to_string(), "2 main f".to_string(), "3 main h".to_string(), "4".to_string()], 1), vec!["start 1 main".to_string(), "start 2 f".to_string(), "end 3 f".to_string(), "start 3 h".to_string(), "end 4 h".to_string(), "end 4 main".to_string()]);
    assert_eq!(steady_events(&["1 f".to_string(), "2 f f".to_string(), "3 f f".to_string()], 2), vec!["start 2 f".to_string(), "start 3 f".to_string()]);
    assert_eq!(steady_events(&["1 a".to_string(), "2 b".to_string(), "3 a".to_string()], 2), Vec::<String>::new());
    assert_eq!(steady_events(&[], 3), Vec::<String>::new());
}
