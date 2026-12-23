pub fn lowest_pass(heights: &[Vec<i64>]) -> i64 {
    todo!()
}

#[test]
fn l12b() {
    assert_eq!(lowest_pass(&[vec![0, 2], vec![1, 3]]), 3);
    assert_eq!(lowest_pass(&[vec![1, 9, 1], vec![1, 9, 1], vec![1, 1, 1]]), 1);
    assert_eq!(lowest_pass(&[vec![5]]), 5);
    assert_eq!(lowest_pass(&[vec![1, 8, 2], vec![7, 9, 2], vec![3, 3, 1]]), 7);
    assert_eq!(lowest_pass(&[vec![3, 1], vec![1, 2]]), 3);
}
