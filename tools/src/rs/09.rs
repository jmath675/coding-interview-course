//@solution
use std::collections::VecDeque;

pub fn spread_time(grid: &[Vec<u8>]) -> i32 {
    let mut grid = grid.to_vec();
    let (rows, cols) = (grid.len(), grid[0].len());
    let (mut queue, mut healthy, mut minutes) = (VecDeque::new(), 0, 0);
    for r in 0..rows {
        for c in 0..cols {
            match grid[r][c] {
                2 => queue.push_back((r, c, 0)), // every source starts at minute 0
                1 => healthy += 1,
                _ => {}
            }
        }
    }
    while let Some((r, c, t)) = queue.pop_front() {
        minutes = t;
        for (dr, dc) in [(1, 0), (-1, 0), (0, 1), (0, -1)] {
            let (nr, nc) = (r.wrapping_add_signed(dr), c.wrapping_add_signed(dc));
            if nr < rows && nc < cols && grid[nr][nc] == 1 {
                grid[nr][nc] = 2; // mark when pushed, not when popped
                healthy -= 1;
                queue.push_back((nr, nc, t + 1));
            }
        }
    }
    if healthy == 0 { minutes } else { -1 }
}
//@stub
pub fn spread_time(grid: &[Vec<u8>]) -> i32 {
    todo!()
}
//@end

#[test]
fn l09() {
    assert_eq!(spread_time(&[vec![2, 1, 1], vec![1, 1, 0], vec![0, 1, 1]]), 4);
    assert_eq!(spread_time(&[vec![2, 1, 1], vec![0, 1, 1], vec![1, 0, 1]]), -1);
    assert_eq!(spread_time(&[vec![0, 2]]), 0);
    assert_eq!(spread_time(&[vec![2, 1, 1, 1, 2]]), 2);
    assert_eq!(spread_time(&[vec![1]]), -1);
}
