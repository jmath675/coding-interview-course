pub fn run_lfu(capacity: i64, ops: &[Vec<i64>]) -> Vec<i64> {
    todo!()
}

#[test]
fn l06b() {
    assert_eq!(run_lfu(2, &[vec![1, 1, 10], vec![1, 2, 20], vec![0, 1], vec![1, 3, 30], vec![0, 2], vec![0, 3]]), vec![10, -1, 30]);
    assert_eq!(run_lfu(2, &[vec![1, 1, 1], vec![1, 2, 2], vec![0, 1], vec![0, 2], vec![1, 3, 3], vec![0, 1], vec![0, 2]]), vec![1, 2, -1, 2]);
    assert_eq!(run_lfu(0, &[vec![1, 1, 1], vec![0, 1]]), vec![-1]);
    assert_eq!(run_lfu(1, &[vec![1, 1, 1], vec![1, 1, 5], vec![0, 1], vec![1, 2, 2], vec![0, 1], vec![0, 2]]), vec![5, -1, 2]);
    assert_eq!(run_lfu(3, &[]), Vec::<i64>::new());
}
