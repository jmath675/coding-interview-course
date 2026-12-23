pub fn best_window(nums: &[i64], k: i64) -> i64 {
    todo!()
}

#[test]
fn l02a() {
    assert_eq!(best_window(&[2, 1, 5, 1, 3, 2], 3), 9);
    assert_eq!(best_window(&[-5, -2, -3], 1), -2);
    assert_eq!(best_window(&[4], 1), 4);
    assert_eq!(best_window(&[1, 2, 3], 3), 6);
    assert_eq!(best_window(&[-1, -1, 5, -9], 2), 4);
}
