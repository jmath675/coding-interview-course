pub fn count_islands(grid: &[Vec<i64>]) -> i64 {
    let mut land = grid.to_vec();
    let mut islands = 0;
    for r in 0..land.len() {
        for c in 0..land[0].len() {
            if land[r][c] == 0 {
                continue;
            }
            islands += 1;
            let mut stack = vec![(r, c)];
            while let Some((y, x)) = stack.pop() {
                match land.get_mut(y).and_then(|row| row.get_mut(x)) {
                    Some(cell) if *cell == 1 => *cell = 0,
                    _ => continue,
                }
                stack.extend([(y + 1, x), (y.wrapping_sub(1), x), (y, x + 1), (y, x.wrapping_sub(1))]);
            }
        }
    }
    islands
}

#[test]
fn l09a() {
    assert_eq!(count_islands(&[vec![1, 1, 0], vec![0, 0, 0], vec![0, 1, 1]]), 2);
    assert_eq!(count_islands(&[vec![1, 0], vec![0, 1]]), 2);
    assert_eq!(count_islands(&[vec![0, 0]]), 0);
    assert_eq!(count_islands(&[vec![1]]), 1);
    assert_eq!(count_islands(&[vec![1, 1, 1], vec![1, 0, 1], vec![1, 1, 1]]), 1);
}
