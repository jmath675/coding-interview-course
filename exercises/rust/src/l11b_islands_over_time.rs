pub fn islands_over_time(rows: i64, cols: i64, adds: &[Vec<i64>]) -> Vec<i64> {
    todo!()
}

#[test]
fn l11b() {
    assert_eq!(islands_over_time(3, 3, &[vec![0, 0], vec![0, 1], vec![1, 2], vec![2, 1]]), vec![1, 1, 2, 3]);
    assert_eq!(islands_over_time(3, 3, &[vec![0, 1], vec![1, 0], vec![1, 2], vec![2, 1], vec![1, 1]]), vec![1, 2, 3, 4, 1]);
    assert_eq!(islands_over_time(1, 1, &[vec![0, 0], vec![0, 0]]), vec![1, 1]);
    assert_eq!(islands_over_time(2, 2, &[]), Vec::<i64>::new());
    assert_eq!(islands_over_time(1, 3, &[vec![0, 0], vec![0, 2], vec![0, 1]]), vec![1, 2, 1]);
}
