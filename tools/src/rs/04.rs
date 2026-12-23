//@solution
pub fn min_rooms(meetings: &[(i32, i32)]) -> i32 {
    let mut events: Vec<(i32, i32)> = meetings
        .iter()
        .flat_map(|&(start, end)| [(start, 1), (end, -1)])
        .collect();
    events.sort_unstable(); // at equal times -1 sorts first: end frees the room
    let (mut rooms, mut best) = (0, 0);
    for (_, delta) in events {
        rooms += delta;
        best = best.max(rooms);
    }
    best
}
//@stub
pub fn min_rooms(meetings: &[(i32, i32)]) -> i32 {
    todo!()
}
//@end

#[test]
fn l04() {
    assert_eq!(min_rooms(&[(0, 30), (5, 10), (15, 20)]), 2);
    assert_eq!(min_rooms(&[(7, 10), (2, 4)]), 1);
    assert_eq!(min_rooms(&[(1, 5), (5, 9)]), 1);
    assert_eq!(min_rooms(&[(1, 4), (2, 5), (3, 6)]), 3);
    assert_eq!(min_rooms(&[]), 0);
}
