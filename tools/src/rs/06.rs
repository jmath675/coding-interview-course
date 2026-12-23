//@solution
use std::collections::HashMap;

struct Node {
    key: i32,
    val: i32,
    prev: usize,
    next: usize,
}

/// Nodes live in a Vec and link by index, which sidesteps ownership cycles.
/// Slot 0 is a sentinel: its next is the newest entry, its prev the oldest.
pub struct LruCache {
    cap: usize,
    map: HashMap<i32, usize>,
    nodes: Vec<Node>,
}

impl LruCache {
    pub fn new(cap: usize) -> Self {
        let sentinel = Node { key: 0, val: 0, prev: 0, next: 0 };
        Self { cap, map: HashMap::new(), nodes: vec![sentinel] }
    }

    fn unlink(&mut self, i: usize) {
        let (p, n) = (self.nodes[i].prev, self.nodes[i].next);
        self.nodes[p].next = n;
        self.nodes[n].prev = p;
    }

    fn push_front(&mut self, i: usize) {
        let first = self.nodes[0].next;
        self.nodes[i].prev = 0;
        self.nodes[i].next = first;
        self.nodes[first].prev = i;
        self.nodes[0].next = i;
    }

    pub fn get(&mut self, key: i32) -> Option<i32> {
        let i = *self.map.get(&key)?;
        self.unlink(i);
        self.push_front(i);
        Some(self.nodes[i].val)
    }

    pub fn put(&mut self, key: i32, val: i32) {
        if self.cap == 0 {
            return;
        }
        let i = if let Some(&i) = self.map.get(&key) {
            self.unlink(i);
            i
        } else if self.map.len() == self.cap {
            let oldest = self.nodes[0].prev; // evict it and reuse its slot
            self.unlink(oldest);
            self.map.remove(&self.nodes[oldest].key);
            oldest
        } else {
            self.nodes.push(Node { key, val, prev: 0, next: 0 });
            self.nodes.len() - 1
        };
        self.nodes[i].key = key;
        self.nodes[i].val = val;
        self.map.insert(key, i);
        self.push_front(i);
    }
}
//@stub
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
//@end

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
