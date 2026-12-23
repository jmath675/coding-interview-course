pub fn fully_connected_at(n: usize, logs: &[(i32, usize, usize)]) -> i32 {
    todo!()
}

#[test]
fn l11() {
    let logs = [(9, 2, 3), (1, 0, 1), (4, 0, 1), (6, 1, 2), (12, 0, 3)];
    assert_eq!(fully_connected_at(4, &logs), 9);
    assert_eq!(fully_connected_at(5, &logs), -1);
    assert_eq!(fully_connected_at(1, &[]), 0);
}
