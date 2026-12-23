pub fn running_median(nums: &[i64]) -> Vec<i64> {
    todo!()
}

#[test]
fn l05b() {
    assert_eq!(running_median(&[5, 2, 8]), vec![10, 7, 10]);
    assert_eq!(running_median(&[1, 1, 1, 1]), vec![2, 2, 2, 2]);
    assert_eq!(running_median(&[3]), vec![6]);
    assert_eq!(running_median(&[]), Vec::<i64>::new());
    assert_eq!(running_median(&[4, 3, 2, 1]), vec![8, 7, 6, 5]);
}
