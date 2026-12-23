pub fn tree_height(parents: &[i64]) -> i64 {
    todo!()
}

#[test]
fn l07a() {
    assert_eq!(tree_height(&[-1, 0, 0, 1]), 3);
    assert_eq!(tree_height(&[-1]), 1);
    assert_eq!(tree_height(&[1, 2, -1]), 3);
    assert_eq!(tree_height(&[3, 3, 3, -1]), 2);
    assert_eq!(tree_height(&[]), 0);
}
