pub fn broadcast_time(n: i64, links: &[Vec<i64>], src: i64) -> i64 {
    todo!()
}

#[test]
fn l12a() {
    assert_eq!(broadcast_time(4, &[vec![1, 0, 1], vec![1, 2, 1], vec![2, 3, 1]], 1), 2);
    assert_eq!(broadcast_time(2, &[vec![0, 1, 5]], 1), -1);
    assert_eq!(broadcast_time(3, &[vec![0, 1, 10], vec![0, 2, 1], vec![2, 1, 2]], 0), 3);
    assert_eq!(broadcast_time(1, &[], 0), 0);
    assert_eq!(broadcast_time(2, &[vec![0, 1, 5], vec![0, 1, 3]], 0), 3);
}
