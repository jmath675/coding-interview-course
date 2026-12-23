pub fn build_order(n: usize, deps: &[(usize, usize)]) -> Option<Vec<usize>> {
    todo!()
}

#[test]
fn l10() {
    assert_eq!(build_order(4, &[(1, 0), (2, 0), (3, 1), (3, 2)]), Some(vec![0, 1, 2, 3]));
    assert_eq!(build_order(3, &[(0, 2)]), Some(vec![1, 2, 0]));
    assert_eq!(build_order(2, &[(0, 1), (1, 0)]), None);
    assert_eq!(build_order(1, &[(0, 0)]), None);
    assert_eq!(build_order(0, &[]), Some(vec![]));
}
