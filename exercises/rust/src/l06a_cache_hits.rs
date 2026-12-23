pub fn cache_hits(requests: &[i64], capacity: i64) -> i64 {
    todo!()
}

#[test]
fn l06a() {
    assert_eq!(cache_hits(&[1, 2, 1, 3, 2], 2), 1);
    assert_eq!(cache_hits(&[1, 1, 1], 1), 2);
    assert_eq!(cache_hits(&[1, 2, 3, 1, 2, 3], 3), 3);
    assert_eq!(cache_hits(&[1, 1], 0), 0);
    assert_eq!(cache_hits(&[], 4), 0);
}
