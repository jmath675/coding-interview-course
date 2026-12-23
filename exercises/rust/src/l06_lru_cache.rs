pub struct LruCache {}

impl LruCache {
    pub fn new(cap: usize) -> Self {
        todo!()
    }
    pub fn get(&mut self, key: i32) -> Option<i32> {
        todo!()
    }
    pub fn put(&mut self, key: i32, val: i32) {
        todo!()
    }
}

#[test]
fn l06() {
    let mut c = LruCache::new(2);
    c.put(1, 1);
    c.put(2, 2);
    assert_eq!(c.get(1), Some(1));
    c.put(3, 3);
    assert_eq!(c.get(2), None);
    c.put(1, 10);
    c.put(4, 4);
    assert_eq!(c.get(3), None);
    assert_eq!(c.get(1), Some(10));
    assert_eq!(c.get(4), Some(4));
    let mut one = LruCache::new(1);
    one.put(1, 1);
    one.put(2, 2);
    assert_eq!(one.get(1), None);
    assert_eq!(one.get(2), Some(2));
}
