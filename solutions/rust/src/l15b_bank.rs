use std::cmp::Reverse;
use std::collections::{BTreeMap, VecDeque};

#[derive(Default)]
struct Bank {
    accounts: BTreeMap<String, (i64, i64)>, // balance, total sent
    pending: VecDeque<(i64, String, i64)>,  // due, name, amount
}

impl Bank {
    fn withdraw(&mut self, name: &str, amount: i64) -> Option<i64> {
        let account = self.accounts.get_mut(name)?;
        if account.0 < amount {
            return None;
        }
        account.0 -= amount;
        account.1 += amount;
        Some(account.0)
    }

    fn top(&self, n: usize) -> String {
        let mut ranked: Vec<_> = self.accounts.iter().map(|(name, a)| (Reverse(a.1), name)).collect();
        ranked.sort();
        let parts: Vec<String> = ranked.iter().take(n).map(|(sent, name)| format!("{name}({})", sent.0)).collect();
        parts.join(",")
    }

    fn run(&mut self, now: i64, op: &str, args: &[&str]) -> Option<String> {
        let amount: i64 = args[args.len() - 1].parse().unwrap();
        let left = match op {
            "TOP" => return Some(self.top(amount as usize)),
            "DEPOSIT" => {
                let account = self.accounts.entry(args[0].to_string()).or_default();
                account.0 += amount;
                account.0
            }
            "PAY" => {
                let left = self.withdraw(args[0], amount)?;
                self.pending.push_back((now + 100, args[0].to_string(), amount * 2 / 100));
                left
            }
            _ => {
                if args[0] == args[1] || !self.accounts.contains_key(args[1]) {
                    return None;
                }
                let left = self.withdraw(args[0], amount)?;
                self.accounts.get_mut(args[1]).unwrap().0 += amount;
                left
            }
        };
        Some(left.to_string())
    }
}

pub fn bank(commands: &[String]) -> Vec<String> {
    let mut bank = Bank::default();
    let mut out = Vec::new();
    for line in commands {
        let parts: Vec<&str> = line.split_whitespace().collect();
        let now: i64 = parts[0].parse().unwrap();
        while bank.pending.front().is_some_and(|p| p.0 <= now) {
            let (_, name, amount) = bank.pending.pop_front().unwrap();
            bank.accounts.get_mut(&name).unwrap().0 += amount;
        }
        out.push(bank.run(now, parts[1], &parts[2..]).unwrap_or("fail".to_string()));
    }
    out
}

#[test]
fn l15b() {
    assert_eq!(bank(&["1 DEPOSIT a 1000".to_string(), "2 PAY a 500".to_string(), "101 DEPOSIT a 0".to_string(), "102 DEPOSIT a 0".to_string()]), vec!["1000".to_string(), "500".to_string(), "500".to_string(), "510".to_string()]);
    assert_eq!(bank(&["1 DEPOSIT a 100".to_string(), "2 DEPOSIT b 50".to_string(), "3 MOVE a b 30".to_string(), "4 PAY b 80".to_string(), "5 TOP 5".to_string()]), vec!["100".to_string(), "50".to_string(), "70".to_string(), "0".to_string(), "b(80),a(30)".to_string()]);
    assert_eq!(bank(&["1 PAY x 5".to_string(), "2 DEPOSIT a 10".to_string(), "3 PAY a 11".to_string(), "4 MOVE a a 1".to_string(), "5 MOVE a z 1".to_string(), "6 TOP 1".to_string()]), vec!["fail".to_string(), "10".to_string(), "fail".to_string(), "fail".to_string(), "fail".to_string(), "a(0)".to_string()]);
    assert_eq!(bank(&["1 DEPOSIT b 9".to_string(), "1 DEPOSIT a 9".to_string(), "2 TOP 2".to_string()]), vec!["9".to_string(), "9".to_string(), "a(0),b(0)".to_string()]);
    assert_eq!(bank(&[]), Vec::<String>::new());
}
