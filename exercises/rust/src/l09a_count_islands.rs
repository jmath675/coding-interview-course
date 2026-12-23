pub fn count_islands(grid: &[Vec<i64>]) -> i64 {
    todo!()
}

#[test]
fn l09a() {
    assert_eq!(count_islands(&[vec![1, 1, 0], vec![0, 0, 0], vec![0, 1, 1]]), 2);
    assert_eq!(count_islands(&[vec![1, 0], vec![0, 1]]), 2);
    assert_eq!(count_islands(&[vec![0, 0]]), 0);
    assert_eq!(count_islands(&[vec![1]]), 1);
    assert_eq!(count_islands(&[vec![1, 1, 1], vec![1, 0, 1], vec![1, 1, 1]]), 1);
}
