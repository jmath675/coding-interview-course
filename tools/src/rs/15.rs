//@solution
use std::collections::{BTreeMap, HashMap};

struct Record {
    ts: u64,
    value: Option<String>,
    expires: Option<u64>,
}

#[derive(Default)]
pub struct Store {
    // key -> field (sorted) -> history in time order
    data: HashMap<String, BTreeMap<String, Vec<Record>>>,
}

fn value_at(history: &[Record], at: u64) -> Option<&str> {
    let i = history.partition_point(|r| r.ts <= at);
    let rec = history[..i].last()?;
    if rec.expires.is_some_and(|e| at >= e) {
        return None;
    }
    rec.value.as_deref()
}

impl Store {
    fn write(&mut self, key: &str, field: &str, rec: Record) {
        let fields = self.data.entry(key.to_string()).or_default();
        fields.entry(field.to_string()).or_default().push(rec);
    }

    pub fn set(&mut self, ts: u64, key: &str, field: &str, value: &str, ttl: Option<u64>) {
        let expires = ttl.map(|t| ts + t);
        self.write(key, field, Record { ts, value: Some(value.to_string()), expires });
    }

    pub fn delete(&mut self, ts: u64, key: &str, field: &str) -> bool {
        let live = self.get(key, field, ts).is_some();
        if live {
            // a tombstone, so history survives
            self.write(key, field, Record { ts, value: None, expires: None });
        }
        live
    }

    pub fn get(&self, key: &str, field: &str, at: u64) -> Option<&str> {
        value_at(self.data.get(key)?.get(field)?, at)
    }

    pub fn scan(&self, key: &str, prefix: &str, at: u64) -> Vec<String> {
        let Some(fields) = self.data.get(key) else { return vec![] };
        fields
            .range(prefix.to_string()..)
            .take_while(|(name, _)| name.starts_with(prefix))
            .filter_map(|(name, history)| Some(format!("{name}={}", value_at(history, at)?)))
            .collect()
    }
}
//@stub
#[derive(Default)]
pub struct Store {}

impl Store {
    pub fn set(&mut self, ts: u64, key: &str, field: &str, value: &str, ttl: Option<u64>) {
        todo!()
    }
    pub fn delete(&mut self, ts: u64, key: &str, field: &str) -> bool {
        todo!()
    }
    pub fn get(&self, key: &str, field: &str, at: u64) -> Option<&str> {
        todo!()
    }
    pub fn scan(&self, key: &str, prefix: &str, at: u64) -> Vec<String> {
        todo!()
    }
}
//@end

#[test]
fn l15() {
    let mut s = Store::default();
    // level 1
    s.set(1, "u1", "name", "ada", None);
    assert_eq!(s.get("u1", "name", 1), Some("ada"));
    assert_eq!(s.get("u1", "nope", 1), None);
    assert_eq!(s.get("nope", "name", 1), None);
    // level 2
    s.set(2, "u1", "nick", "al", None);
    s.set(3, "u1", "age", "36", None);
    assert_eq!(s.scan("u1", "n", 3), ["name=ada", "nick=al"]);
    assert_eq!(s.scan("u1", "", 3), ["age=36", "name=ada", "nick=al"]);
    // level 3
    s.set(10, "u1", "token", "x", Some(5));
    assert_eq!(s.get("u1", "token", 14), Some("x"));
    assert_eq!(s.get("u1", "token", 15), None);
    assert!(!s.delete(16, "u1", "token"));
    assert!(s.delete(20, "u1", "name"));
    assert_eq!(s.scan("u1", "n", 21), ["nick=al"]);
    // level 4
    s.set(30, "u1", "name", "grace", None);
    assert_eq!(s.get("u1", "name", 19), Some("ada"));
    assert_eq!(s.get("u1", "name", 25), None);
    assert_eq!(s.get("u1", "name", 30), Some("grace"));
    assert_eq!(s.get("u1", "name", 0), None);
}
