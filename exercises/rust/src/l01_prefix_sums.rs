pub fn count_subarrays(nums: &[i64], k: i64) -> i64 {
    todo!()
}

#[test]
fn l01() {
    assert_eq!(count_subarrays(&[1, 1, 1], 2), 2);
    assert_eq!(count_subarrays(&[3, 4, -7, 1, 3, 3, 1, -4], 7), 4);
    assert_eq!(count_subarrays(&[0, 0, 0], 0), 6);
    assert_eq!(count_subarrays(&[], 0), 0);
}
