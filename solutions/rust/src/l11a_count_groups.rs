pub fn count_groups(n: i64, pairs: &[Vec<i64>]) -> i64 {
    fn find(parent: &mut [usize], mut x: usize) -> usize {
        while parent[x] != x {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        x
    }
    let mut parent: Vec<usize> = (0..n as usize).collect();
    let mut groups = n;
    for p in pairs {
        let a = find(&mut parent, p[0] as usize);
        let b = find(&mut parent, p[1] as usize);
        if a != b {
            parent[a] = b;
            groups -= 1;
        }
    }
    groups
}

#[test]
fn l11a() {
    assert_eq!(count_groups(5, &[vec![0, 1], vec![1, 2], vec![3, 4]]), 2);
    assert_eq!(count_groups(3, &[]), 3);
    assert_eq!(count_groups(3, &[vec![0, 1], vec![1, 0], vec![0, 0]]), 2);
    assert_eq!(count_groups(4, &[vec![0, 1], vec![2, 3], vec![1, 2]]), 1);
    assert_eq!(count_groups(0, &[]), 0);
}
