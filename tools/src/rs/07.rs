pub struct Tree {
    pub left: Link,
    pub right: Link,
}
pub type Link = Option<Box<Tree>>;

//@solution
pub fn diameter(root: &Link) -> usize {
    fn height(node: &Link, best: &mut usize) -> usize {
        let Some(node) = node else { return 0 };
        let l = height(&node.left, best);
        let r = height(&node.right, best);
        *best = (*best).max(l + r); // path that bends at this node
        1 + l.max(r) // path the parent can extend
    }
    let mut best = 0;
    height(root, &mut best);
    best
}
//@stub
pub fn diameter(root: &Link) -> usize {
    todo!()
}
//@end

#[test]
fn l07() {
    fn t(left: Link, right: Link) -> Link {
        Some(Box::new(Tree { left, right }))
    }
    let leaf = || t(None, None);
    assert_eq!(diameter(&None), 0);
    assert_eq!(diameter(&leaf()), 0);
    assert_eq!(diameter(&t(t(leaf(), leaf()), leaf())), 3);
    // the longest path does not pass through the root
    let deep = t(t(t(t(leaf(), None), None), t(None, t(None, leaf()))), None);
    assert_eq!(diameter(&deep), 6);
}
