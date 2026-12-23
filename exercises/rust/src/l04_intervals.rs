pub fn min_rooms(meetings: &[(i32, i32)]) -> i32 {
    todo!()
}

#[test]
fn l04() {
    assert_eq!(min_rooms(&[(0, 30), (5, 10), (15, 20)]), 2);
    assert_eq!(min_rooms(&[(7, 10), (2, 4)]), 1);
    assert_eq!(min_rooms(&[(1, 5), (5, 9)]), 1);
    assert_eq!(min_rooms(&[(1, 4), (2, 5), (3, 6)]), 3);
    assert_eq!(min_rooms(&[]), 0);
}
