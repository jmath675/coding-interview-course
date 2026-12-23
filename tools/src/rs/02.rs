//@solution
use std::collections::HashMap;

pub fn longest_k_distinct(s: &str, k: usize) -> usize {
    let bytes = s.as_bytes(); // O(1) indexing, fine for ASCII input
    let mut count: HashMap<u8, usize> = HashMap::new();
    let (mut left, mut best) = (0, 0);
    for right in 0..bytes.len() {
        *count.entry(bytes[right]).or_insert(0) += 1;
        while count.len() > k {
            // shrink until valid again
            let out = bytes[left];
            let n = count.get_mut(&out).unwrap();
            *n -= 1;
            if *n == 0 {
                count.remove(&out);
            }
            left += 1;
        }
        best = best.max(right + 1 - left); // this order avoids usize underflow
    }
    best
}
//@stub
pub fn longest_k_distinct(s: &str, k: usize) -> usize {
    todo!()
}
//@end

#[test]
fn l02() {
    assert_eq!(longest_k_distinct("eceba", 2), 3);
    assert_eq!(longest_k_distinct("aa", 1), 2);
    assert_eq!(longest_k_distinct("abaccc", 2), 4);
    assert_eq!(longest_k_distinct("abc", 0), 0);
    assert_eq!(longest_k_distinct("", 3), 0);
}
