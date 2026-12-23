pub fn count_routes(grid: &[Vec<i64>]) -> i64 {
    let cols = grid[0].len();
    let mut routes = vec![0; cols];
    routes[0] = 1;
    for row in grid {
        for c in 0..cols {
            if row[c] == 1 {
                routes[c] = 0;
            } else if c > 0 {
                routes[c] += routes[c - 1];
            }
        }
    }
    routes[cols - 1]
}

#[test]
fn l14a() {
    assert_eq!(count_routes(&[vec![0, 0, 0], vec![0, 1, 0], vec![0, 0, 0]]), 2);
    assert_eq!(count_routes(&[vec![0, 0], vec![0, 0]]), 2);
    assert_eq!(count_routes(&[vec![1]]), 0);
    assert_eq!(count_routes(&[vec![0]]), 1);
    assert_eq!(count_routes(&[vec![0, 1], vec![1, 0]]), 0);
}
