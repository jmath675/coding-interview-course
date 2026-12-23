pub fn max_profit(jobs: &[(i32, i32, i32)]) -> i32 {
    todo!()
}

#[test]
fn l13() {
    assert_eq!(max_profit(&[(1, 3, 50), (2, 4, 10), (3, 5, 40), (3, 6, 70)]), 120);
    assert_eq!(max_profit(&[(1, 2, 20), (1, 3, 20), (1, 4, 100), (2, 5, 70), (3, 5, 60)]), 100);
    assert_eq!(max_profit(&[(1, 2, 5), (1, 3, 6), (1, 4, 4)]), 6);
    assert_eq!(max_profit(&[]), 0);
}
