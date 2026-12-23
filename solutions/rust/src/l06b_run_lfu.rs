use std::collections::{BTreeSet, HashMap};

/// Uses an ordered set of (uses, last used, key), so each step is O(log n).
pub fn run_lfu(capacity: i64, ops: &[Vec<i64>]) -> Vec<i64> {
    let mut entries: HashMap<i64, (i64, i64, usize)> = HashMap::new(); // value, uses, last used
    let mut order: BTreeSet<(i64, usize, i64)> = BTreeSet::new();
    let mut out = Vec::new();
    for (now, op) in ops.iter().enumerate() {
        let key = op[1];
        if let Some((value, uses, last)) = entries.get_mut(&key) {
            if op[0] == 0 {
                out.push(*value);
            } else {
                *value = op[2];
            }
            order.remove(&(*uses, *last, key));
            *uses += 1;
            *last = now;
            order.insert((*uses, now, key));
        } else if op[0] == 0 {
            out.push(-1);
        } else if capacity > 0 {
            if entries.len() as i64 == capacity {
                let (_, _, old) = order.pop_first().unwrap();
                entries.remove(&old);
            }
            entries.insert(key, (op[2], 1, now));
            order.insert((1, now, key));
        }
    }
    out
}

#[test]
fn l06b() {
    assert_eq!(run_lfu(2, &[vec![1, 1, 10], vec![1, 2, 20], vec![0, 1], vec![1, 3, 30], vec![0, 2], vec![0, 3]]), vec![10, -1, 30]);
    assert_eq!(run_lfu(2, &[vec![1, 1, 1], vec![1, 2, 2], vec![0, 1], vec![0, 2], vec![1, 3, 3], vec![0, 1], vec![0, 2]]), vec![1, 2, -1, 2]);
    assert_eq!(run_lfu(0, &[vec![1, 1, 1], vec![0, 1]]), vec![-1]);
    assert_eq!(run_lfu(1, &[vec![1, 1, 1], vec![1, 1, 5], vec![0, 1], vec![1, 2, 2], vec![0, 1], vec![0, 2]]), vec![5, -1, 2]);
    assert_eq!(run_lfu(3, &[]), Vec::<i64>::new());
}
