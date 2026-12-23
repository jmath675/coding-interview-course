pub fn bank(commands: &[String]) -> Vec<String> {
    todo!()
}

#[test]
fn l15b() {
    assert_eq!(bank(&["1 DEPOSIT a 1000".to_string(), "2 PAY a 500".to_string(), "101 DEPOSIT a 0".to_string(), "102 DEPOSIT a 0".to_string()]), vec!["1000".to_string(), "500".to_string(), "500".to_string(), "510".to_string()]);
    assert_eq!(bank(&["1 DEPOSIT a 100".to_string(), "2 DEPOSIT b 50".to_string(), "3 MOVE a b 30".to_string(), "4 PAY b 80".to_string(), "5 TOP 5".to_string()]), vec!["100".to_string(), "50".to_string(), "70".to_string(), "0".to_string(), "b(80),a(30)".to_string()]);
    assert_eq!(bank(&["1 PAY x 5".to_string(), "2 DEPOSIT a 10".to_string(), "3 PAY a 11".to_string(), "4 MOVE a a 1".to_string(), "5 MOVE a z 1".to_string(), "6 TOP 1".to_string()]), vec!["fail".to_string(), "10".to_string(), "fail".to_string(), "fail".to_string(), "fail".to_string(), "a(0)".to_string()]);
    assert_eq!(bank(&["1 DEPOSIT b 9".to_string(), "1 DEPOSIT a 9".to_string(), "2 TOP 2".to_string()]), vec!["9".to_string(), "9".to_string(), "a(0),b(0)".to_string()]);
    assert_eq!(bank(&[]), Vec::<String>::new());
}
