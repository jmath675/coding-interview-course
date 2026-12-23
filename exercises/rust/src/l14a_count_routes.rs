pub fn count_routes(grid: &[Vec<i64>]) -> i64 {
    todo!()
}

#[test]
fn l14a() {
    assert_eq!(count_routes(&[vec![0, 0, 0], vec![0, 1, 0], vec![0, 0, 0]]), 2);
    assert_eq!(count_routes(&[vec![0, 0], vec![0, 0]]), 2);
    assert_eq!(count_routes(&[vec![1]]), 0);
    assert_eq!(count_routes(&[vec![0]]), 1);
    assert_eq!(count_routes(&[vec![0, 1], vec![1, 0]]), 0);
}
