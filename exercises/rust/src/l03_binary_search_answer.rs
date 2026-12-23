pub fn min_capacity(weights: &[u64], days: usize) -> u64 {
    todo!()
}

#[test]
fn l03() {
    assert_eq!(min_capacity(&[1, 2, 3, 4, 5, 6, 7, 8, 9, 10], 5), 15);
    assert_eq!(min_capacity(&[3, 2, 2, 4, 1, 4], 3), 6);
    assert_eq!(min_capacity(&[1, 2, 3, 1, 1], 4), 3);
    assert_eq!(min_capacity(&[7], 1), 7);
}
