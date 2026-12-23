use std::collections::HashMap;

pub fn count_rectangles(grid: &[Vec<i64>], k: i64) -> i64 {
    let mut total = 0;
    for top in 0..grid.len() {
        let mut columns = vec![0; grid[0].len()];
        for row in &grid[top..] {
            let mut seen = HashMap::from([(0, 1)]);
            let mut prefix = 0;
            for (sum, value) in columns.iter_mut().zip(row) {
                *sum += value;
                prefix += *sum;
                total += seen.get(&(prefix - k)).copied().unwrap_or(0);
                *seen.entry(prefix).or_insert(0) += 1;
            }
        }
    }
    total
}

#[test]
fn l01b() {
    assert_eq!(count_rectangles(&[vec![1, 1], vec![1, 1]], 2), 4);
    assert_eq!(count_rectangles(&[vec![0, 1, 0], vec![1, 1, 1], vec![0, 1, 0]], 0), 4);
    assert_eq!(count_rectangles(&[vec![1, -1], vec![-1, 1]], 0), 5);
    assert_eq!(count_rectangles(&[vec![5]], 5), 1);
    assert_eq!(count_rectangles(&[vec![5]], 0), 0);
}
