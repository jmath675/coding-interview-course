use std::collections::VecDeque;

pub fn shortest_path(grid: &[Vec<i64>], breaks: i64) -> i64 {
    let (rows, cols) = (grid.len(), grid[0].len());
    let mut most_left = vec![vec![-1; cols]; rows];
    most_left[0][0] = breaks;
    let mut queue = VecDeque::from([(0, 0, breaks, 0)]);
    while let Some((r, c, left, steps)) = queue.pop_front() {
        if (r, c) == (rows - 1, cols - 1) {
            return steps;
        }
        for (dr, dc) in [(1, 0), (-1, 0), (0, 1), (0, -1)] {
            let (nr, nc) = (r.wrapping_add_signed(dr), c.wrapping_add_signed(dc));
            if nr < rows && nc < cols {
                let after = left - grid[nr][nc];
                if after > most_left[nr][nc] {
                    most_left[nr][nc] = after;
                    queue.push_back((nr, nc, after, steps + 1));
                }
            }
        }
    }
    -1
}

#[test]
fn l09b() {
    assert_eq!(shortest_path(&[vec![0, 0, 0], vec![1, 1, 0], vec![0, 0, 0], vec![0, 1, 1], vec![0, 0, 0]], 1), 6);
    assert_eq!(shortest_path(&[vec![0, 1, 1], vec![1, 1, 1], vec![1, 0, 0]], 1), -1);
    assert_eq!(shortest_path(&[vec![0]], 0), 0);
    assert_eq!(shortest_path(&[vec![0, 0, 0], vec![1, 1, 0], vec![0, 0, 0], vec![0, 1, 1], vec![0, 0, 0]], 0), 10);
    assert_eq!(shortest_path(&[vec![0, 1], vec![1, 0]], 1), 2);
}
