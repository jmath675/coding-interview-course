pub fn build_time(times: &[i64], deps: &[Vec<i64>]) -> i64 {
    todo!()
}

#[test]
fn l10b() {
    assert_eq!(build_time(&[3, 2, 4], &[vec![2, 0], vec![2, 1]]), 7);
    assert_eq!(build_time(&[5, 1, 1], &[vec![1, 0], vec![2, 1]]), 7);
    assert_eq!(build_time(&[1, 1], &[vec![0, 1], vec![1, 0]]), -1);
    assert_eq!(build_time(&[4, 9], &[]), 9);
    assert_eq!(build_time(&[], &[]), 0);
}
