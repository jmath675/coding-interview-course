use std::cmp::Reverse;
use std::collections::BinaryHeap;

pub fn lowest_pass(heights: &[Vec<i64>]) -> i64 {
    let (rows, cols) = (heights.len(), heights[0].len());
    let mut seen = vec![vec![false; cols]; rows];
    seen[0][0] = true;
    let mut heap = BinaryHeap::from([Reverse((heights[0][0], 0, 0))]);
    while let Some(Reverse((high, r, c))) = heap.pop() {
        if (r, c) == (rows - 1, cols - 1) {
            return high;
        }
        for (dr, dc) in [(1, 0), (-1, 0), (0, 1), (0, -1)] {
            let (nr, nc) = (r.wrapping_add_signed(dr), c.wrapping_add_signed(dc));
            if nr < rows && nc < cols && !seen[nr][nc] {
                seen[nr][nc] = true;
                heap.push(Reverse((high.max(heights[nr][nc]), nr, nc)));
            }
        }
    }
    unreachable!("the grid is connected")
}

#[test]
fn l12b() {
    assert_eq!(lowest_pass(&[vec![0, 2], vec![1, 3]]), 3);
    assert_eq!(lowest_pass(&[vec![1, 9, 1], vec![1, 9, 1], vec![1, 1, 1]]), 1);
    assert_eq!(lowest_pass(&[vec![5]]), 5);
    assert_eq!(lowest_pass(&[vec![1, 8, 2], vec![7, 9, 2], vec![3, 3, 1]]), 7);
    assert_eq!(lowest_pass(&[vec![3, 1], vec![1, 2]]), 3);
}
