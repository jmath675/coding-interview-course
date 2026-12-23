pub fn cache_hits(requests: &[i64], capacity: i64) -> i64 {
    let capacity = capacity as usize;
    let mut cached: Vec<i64> = Vec::new(); // oldest first
    let mut hits = 0;
    for &key in requests {
        if let Some(i) = cached.iter().position(|&k| k == key) {
            hits += 1;
            cached.remove(i);
        } else if cached.len() == capacity {
            if capacity == 0 {
                continue;
            }
            cached.remove(0);
        }
        cached.push(key);
    }
    hits
}

#[test]
fn l06a() {
    assert_eq!(cache_hits(&[1, 2, 1, 3, 2], 2), 1);
    assert_eq!(cache_hits(&[1, 1, 1], 1), 2);
    assert_eq!(cache_hits(&[1, 2, 3, 1, 2, 3], 3), 3);
    assert_eq!(cache_hits(&[1, 1], 0), 0);
    assert_eq!(cache_hits(&[], 4), 0);
}
