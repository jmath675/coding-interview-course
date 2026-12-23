pub fn heaviest_path(values: &[i64], left: &[i64], right: &[i64]) -> i64 {
    todo!()
}

#[test]
fn l07b() {
    assert_eq!(heaviest_path(&[1, 2, 3], &[1, -1, -1], &[2, -1, -1]), 6);
    assert_eq!(heaviest_path(&[-10, 9, 20, 15, 7], &[1, -1, 3, -1, -1], &[2, -1, 4, -1, -1]), 42);
    assert_eq!(heaviest_path(&[-3], &[-1], &[-1]), -3);
    assert_eq!(heaviest_path(&[2, -1], &[1, -1], &[-1, -1]), 2);
    assert_eq!(heaviest_path(&[-2, -5, -1], &[1, -1, -1], &[2, -1, -1]), -1);
}
