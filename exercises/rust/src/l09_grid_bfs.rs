pub fn spread_time(grid: &[Vec<u8>]) -> i32 {
    todo!()
}

#[test]
fn l09() {
    assert_eq!(spread_time(&[vec![2, 1, 1], vec![1, 1, 0], vec![0, 1, 1]]), 4);
    assert_eq!(spread_time(&[vec![2, 1, 1], vec![0, 1, 1], vec![1, 0, 1]]), -1);
    assert_eq!(spread_time(&[vec![0, 2]]), 0);
    assert_eq!(spread_time(&[vec![2, 1, 1, 1, 2]]), 2);
    assert_eq!(spread_time(&[vec![1]]), -1);
}
