pub fn count_rectangles(grid: &[Vec<i64>], k: i64) -> i64 {
    todo!()
}

#[test]
fn l01b() {
    assert_eq!(count_rectangles(&[vec![1, 1], vec![1, 1]], 2), 4);
    assert_eq!(count_rectangles(&[vec![0, 1, 0], vec![1, 1, 1], vec![0, 1, 0]], 0), 4);
    assert_eq!(count_rectangles(&[vec![1, -1], vec![-1, 1]], 0), 5);
    assert_eq!(count_rectangles(&[vec![5]], 5), 1);
    assert_eq!(count_rectangles(&[vec![5]], 0), 0);
}
