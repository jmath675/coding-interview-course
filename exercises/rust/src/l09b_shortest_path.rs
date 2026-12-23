pub fn shortest_path(grid: &[Vec<i64>], breaks: i64) -> i64 {
    todo!()
}

#[test]
fn l09b() {
    assert_eq!(shortest_path(&[vec![0, 0, 0], vec![1, 1, 0], vec![0, 0, 0], vec![0, 1, 1], vec![0, 0, 0]], 1), 6);
    assert_eq!(shortest_path(&[vec![0, 1, 1], vec![1, 1, 1], vec![1, 0, 0]], 1), -1);
    assert_eq!(shortest_path(&[vec![0]], 0), 0);
    assert_eq!(shortest_path(&[vec![0, 0, 0], vec![1, 1, 0], vec![0, 0, 0], vec![0, 1, 1], vec![0, 0, 0]], 0), 10);
    assert_eq!(shortest_path(&[vec![0, 1], vec![1, 0]], 1), 2);
}
