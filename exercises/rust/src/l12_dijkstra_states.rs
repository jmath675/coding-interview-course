pub fn cheapest(
    n: usize, roads: &[(usize, usize, u64)], src: usize, dst: usize, coupons: usize,
) -> Option<u64> {
    todo!()
}

#[test]
fn l12() {
    let roads = [(0, 1, 4), (2, 1, 3), (1, 4, 11), (3, 2, 3), (3, 4, 2)];
    assert_eq!(cheapest(5, &roads, 0, 4, 0), Some(12));
    assert_eq!(cheapest(5, &roads, 0, 4, 1), Some(9));
    assert_eq!(cheapest(5, &roads, 0, 4, 9), Some(5));
    assert_eq!(cheapest(3, &[(0, 1, 5)], 0, 2, 1), None);
    assert_eq!(cheapest(1, &[], 0, 0, 0), Some(0));
}
