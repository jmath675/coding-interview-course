pub fn take_turns(lists: &[Vec<i64>]) -> Vec<i64> {
    let longest = lists.iter().map(Vec::len).max().unwrap_or(0);
    (0..longest).flat_map(|i| lists.iter().filter_map(move |l| l.get(i).copied())).collect()
}

#[test]
fn l16a() {
    assert_eq!(take_turns(&[vec![1, 2, 3], vec![4], vec![5, 6]]), vec![1, 4, 5, 2, 6, 3]);
    assert_eq!(take_turns(&[vec![], vec![7]]), vec![7]);
    assert_eq!(take_turns(&[]), Vec::<i64>::new());
    assert_eq!(take_turns(&[vec![1, 2]]), vec![1, 2]);
    assert_eq!(take_turns(&[vec![], vec![]]), Vec::<i64>::new());
}
