pub fn count_queens(n: i64) -> i64 {
    todo!()
}

#[test]
fn l08b() {
    assert_eq!(count_queens(4), 2);
    assert_eq!(count_queens(1), 1);
    assert_eq!(count_queens(2), 0);
    assert_eq!(count_queens(6), 4);
    assert_eq!(count_queens(8), 92);
}
