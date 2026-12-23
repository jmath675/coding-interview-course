pub fn ledger(commands: &[String]) -> Vec<String> {
    todo!()
}

#[test]
fn l15a() {
    assert_eq!(ledger(&["OPEN a".to_string(), "DEPOSIT a 50".to_string(), "DEPOSIT a 25".to_string(), "BALANCE a".to_string()]), vec!["ok".to_string(), "50".to_string(), "75".to_string(), "75".to_string()]);
    assert_eq!(ledger(&["BALANCE a".to_string(), "OPEN a".to_string(), "OPEN a".to_string()]), vec!["missing".to_string(), "ok".to_string(), "exists".to_string()]);
    assert_eq!(ledger(&["DEPOSIT z 5".to_string()]), vec!["missing".to_string()]);
    assert_eq!(ledger(&[]), Vec::<String>::new());
    assert_eq!(ledger(&["OPEN a".to_string(), "OPEN b".to_string(), "DEPOSIT b 7".to_string(), "BALANCE a".to_string()]), vec!["ok".to_string(), "ok".to_string(), "7".to_string(), "0".to_string()]);
}
