pub struct Tree {
    pub left: Link,
    pub right: Link,
}
pub type Link = Option<Box<Tree>>;

pub fn diameter(root: &Link) -> usize {
    todo!()
}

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
