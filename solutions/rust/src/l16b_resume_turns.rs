pub fn resume_turns(lists: &[Vec<i64>], skip: i64, take: i64) -> Vec<i64> {
    let skip = skip as usize;
    let read_after = |rounds: usize| lists.iter().map(|l| l.len().min(rounds)).sum::<usize>();
    let longest = lists.iter().map(Vec::len).max().unwrap_or(0);
    let (mut lo, mut hi) = (0, longest);
    while lo < hi {
        let mid = lo + (hi - lo + 1) / 2; // last round that starts at or before skip
        if read_after(mid) <= skip {
            lo = mid;
        } else {
            hi = mid - 1;
        }
    }
    let left = skip - read_after(lo);
    (lo..longest)
        .flat_map(|i| lists.iter().filter_map(move |l| l.get(i).copied()))
        .skip(left)
        .take(take as usize)
        .collect()
}

#[test]
fn l16b() {
    assert_eq!(resume_turns(&[vec![1, 2, 3], vec![4], vec![5, 6]], 2, 3), vec![5, 2, 6]);
    assert_eq!(resume_turns(&[vec![1, 2, 3], vec![4], vec![5, 6]], 0, 99), vec![1, 4, 5, 2, 6, 3]);
    assert_eq!(resume_turns(&[vec![1, 2, 3], vec![4], vec![5, 6]], 6, 2), Vec::<i64>::new());
    assert_eq!(resume_turns(&[], 0, 5), Vec::<i64>::new());
    assert_eq!(resume_turns(&[vec![1, 2, 3, 4], vec![]], 3, 1), vec![4]);
}
