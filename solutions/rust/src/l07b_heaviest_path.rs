pub fn heaviest_path(values: &[i64], left: &[i64], right: &[i64]) -> i64 {
    fn down(i: i64, tree: (&[i64], &[i64], &[i64]), best: &mut i64) -> i64 {
        if i == -1 {
            return 0;
        }
        let (value, i) = (tree.0[i as usize], i as usize);
        let l = down(tree.1[i], tree, best).max(0);
        let r = down(tree.2[i], tree, best).max(0);
        *best = (*best).max(value + l + r);
        value + l.max(r)
    }
    let mut best = values[0];
    down(0, (values, left, right), &mut best);
    best
}

#[test]
fn l07b() {
    assert_eq!(heaviest_path(&[1, 2, 3], &[1, -1, -1], &[2, -1, -1]), 6);
    assert_eq!(heaviest_path(&[-10, 9, 20, 15, 7], &[1, -1, 3, -1, -1], &[2, -1, 4, -1, -1]), 42);
    assert_eq!(heaviest_path(&[-3], &[-1], &[-1]), -3);
    assert_eq!(heaviest_path(&[2, -1], &[1, -1], &[-1, -1]), 2);
    assert_eq!(heaviest_path(&[-2, -5, -1], &[1, -1, -1], &[2, -1, -1]), -1);
}
