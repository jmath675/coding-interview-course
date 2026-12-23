pub fn merge_k(lists: &[Vec<i32>]) -> Vec<i32> {
    todo!()
}

#[test]
fn l05() {
    assert_eq!(merge_k(&[vec![1, 4, 5], vec![1, 3, 4], vec![2, 6]]), [1, 1, 2, 3, 4, 4, 5, 6]);
    assert_eq!(merge_k(&[vec![], vec![0], vec![]]), [0]);
    assert!(merge_k(&[]).is_empty());
    assert_eq!(merge_k(&[vec![-3, -1], vec![-2]]), [-3, -2, -1]);
}
