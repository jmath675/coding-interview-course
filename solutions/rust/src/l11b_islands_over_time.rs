pub fn islands_over_time(rows: i64, cols: i64, adds: &[Vec<i64>]) -> Vec<i64> {
    fn find(parent: &mut [usize], mut x: usize) -> usize {
        while parent[x] != x {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        x
    }
    const WATER: usize = usize::MAX;
    let mut parent = vec![WATER; (rows * cols) as usize];
    let mut islands = 0;
    let mut out = Vec::new();
    for add in adds {
        let here = (add[0] * cols + add[1]) as usize;
        if parent[here] == WATER {
            parent[here] = here;
            islands += 1;
            for (dr, dc) in [(1, 0), (-1, 0), (0, 1), (0, -1)] {
                let (r, c) = (add[0] + dr, add[1] + dc);
                if r < 0 || r >= rows || c < 0 || c >= cols {
                    continue;
                }
                let near = (r * cols + c) as usize;
                if parent[near] == WATER {
                    continue;
                }
                let (a, b) = (find(&mut parent, near), find(&mut parent, here));
                if a != b {
                    parent[a] = b;
                    islands -= 1;
                }
            }
        }
        out.push(islands);
    }
    out
}

#[test]
fn l11b() {
    assert_eq!(islands_over_time(3, 3, &[vec![0, 0], vec![0, 1], vec![1, 2], vec![2, 1]]), vec![1, 1, 2, 3]);
    assert_eq!(islands_over_time(3, 3, &[vec![0, 1], vec![1, 0], vec![1, 2], vec![2, 1], vec![1, 1]]), vec![1, 2, 3, 4, 1]);
    assert_eq!(islands_over_time(1, 1, &[vec![0, 0], vec![0, 0]]), vec![1, 1]);
    assert_eq!(islands_over_time(2, 2, &[]), Vec::<i64>::new());
    assert_eq!(islands_over_time(1, 3, &[vec![0, 0], vec![0, 2], vec![0, 1]]), vec![1, 2, 1]);
}
