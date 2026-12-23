pub fn can_finish(n: i64, deps: &[Vec<i64>]) -> bool {
    todo!()
}

#[test]
fn l10a() {
    assert_eq!(can_finish(2, &[vec![1, 0]]), true);
    assert_eq!(can_finish(2, &[vec![1, 0], vec![0, 1]]), false);
    assert_eq!(can_finish(3, &[]), true);
    assert_eq!(can_finish(4, &[vec![1, 0], vec![2, 1], vec![3, 2], vec![1, 3]]), false);
    assert_eq!(can_finish(0, &[]), true);
}
