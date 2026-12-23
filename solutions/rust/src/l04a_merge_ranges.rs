pub fn merge_ranges(ranges: &[Vec<i64>]) -> Vec<Vec<i64>> {
    let mut sorted = ranges.to_vec();
    sorted.sort();
    let mut out: Vec<Vec<i64>> = Vec::new();
    for r in sorted {
        match out.last_mut() {
            Some(last) if r[0] <= last[1] => last[1] = last[1].max(r[1]),
            _ => out.push(r),
        }
    }
    out
}

#[test]
fn l04a() {
    assert_eq!(merge_ranges(&[vec![1, 3], vec![2, 6], vec![8, 10]]), vec![vec![1, 6], vec![8, 10]]);
    assert_eq!(merge_ranges(&[vec![4, 5], vec![1, 4]]), vec![vec![1, 5]]);
    assert_eq!(merge_ranges(&[vec![1, 9], vec![2, 3]]), vec![vec![1, 9]]);
    assert_eq!(merge_ranges(&[]), Vec::<Vec<i64>>::new());
    assert_eq!(merge_ranges(&[vec![1, 2], vec![3, 4]]), vec![vec![1, 2], vec![3, 4]]);
}
