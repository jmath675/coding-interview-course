pub fn tree_height(parents: &[i64]) -> i64 {
    let mut children = vec![Vec::new(); parents.len()];
    let mut level = Vec::new();
    for (node, &parent) in parents.iter().enumerate() {
        if parent == -1 {
            level.push(node);
        } else {
            children[parent as usize].push(node);
        }
    }
    let mut height = 0;
    while !level.is_empty() {
        height += 1;
        level = level.iter().flat_map(|&node| children[node].clone()).collect();
    }
    height
}

#[test]
fn l07a() {
    assert_eq!(tree_height(&[-1, 0, 0, 1]), 3);
    assert_eq!(tree_height(&[-1]), 1);
    assert_eq!(tree_height(&[1, 2, -1]), 3);
    assert_eq!(tree_height(&[3, 3, 3, -1]), 2);
    assert_eq!(tree_height(&[]), 0);
}
