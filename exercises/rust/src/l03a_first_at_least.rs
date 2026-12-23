pub fn first_at_least(nums: &[i64], x: i64) -> i64 {
    todo!()
}

#[test]
fn l03a() {
    assert_eq!(first_at_least(&[1, 3, 3, 7], 3), 1);
    assert_eq!(first_at_least(&[1, 3, 3, 7], 4), 3);
    assert_eq!(first_at_least(&[1, 3, 3, 7], 9), 4);
    assert_eq!(first_at_least(&[1, 3, 3, 7], 0), 0);
    assert_eq!(first_at_least(&[], 5), 0);
}
