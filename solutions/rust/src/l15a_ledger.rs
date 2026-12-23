use std::collections::HashMap;

pub fn ledger(commands: &[String]) -> Vec<String> {
    let mut balance: HashMap<&str, i64> = HashMap::new();
    let mut out = Vec::new();
    for line in commands {
        let parts: Vec<&str> = line.split_whitespace().collect();
        let reply = match (parts[0], balance.get_mut(parts[1])) {
            ("OPEN", Some(_)) => "exists".to_string(),
            ("OPEN", None) => {
                balance.insert(parts[1], 0);
                "ok".to_string()
            }
            (_, None) => "missing".to_string(),
            ("DEPOSIT", Some(amount)) => {
                *amount += parts[2].parse::<i64>().unwrap();
                amount.to_string()
            }
            (_, Some(amount)) => amount.to_string(),
        };
        out.push(reply);
    }
    out
}

#[test]
fn l15a() {
    assert_eq!(ledger(&["OPEN a".to_string(), "DEPOSIT a 50".to_string(), "DEPOSIT a 25".to_string(), "BALANCE a".to_string()]), vec!["ok".to_string(), "50".to_string(), "75".to_string(), "75".to_string()]);
    assert_eq!(ledger(&["BALANCE a".to_string(), "OPEN a".to_string(), "OPEN a".to_string()]), vec!["missing".to_string(), "ok".to_string(), "exists".to_string()]);
    assert_eq!(ledger(&["DEPOSIT z 5".to_string()]), vec!["missing".to_string()]);
    assert_eq!(ledger(&[]), Vec::<String>::new());
    assert_eq!(ledger(&["OPEN a".to_string(), "OPEN b".to_string(), "DEPOSIT b 7".to_string(), "BALANCE a".to_string()]), vec!["ok".to_string(), "ok".to_string(), "7".to_string(), "0".to_string()]);
}
