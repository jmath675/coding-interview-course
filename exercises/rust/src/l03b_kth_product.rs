pub fn kth_product(rows: i64, cols: i64, k: i64) -> i64 {
    todo!()
}

#[test]
fn l03b() {
    assert_eq!(kth_product(3, 3, 5), 3);
    assert_eq!(kth_product(2, 3, 6), 6);
    assert_eq!(kth_product(1, 1, 1), 1);
    assert_eq!(kth_product(4, 5, 10), 6);
    assert_eq!(kth_product(30000, 30000, 900000000), 900000000);
}
