use std::collections::HashMap;

pub fn shortest_cover(s: &str, need: &str) -> i64 {
    let s = s.as_bytes();
    let mut want: HashMap<u8, i64> = HashMap::new();
    for b in need.bytes() {
        *want.entry(b).or_insert(0) += 1;
    }
    let (mut missing, mut left, mut best) = (need.len(), 0, 0);
    for right in 0..s.len() {
        let count = want.entry(s[right]).or_insert(0);
        if *count > 0 {
            missing -= 1;
        }
        *count -= 1; // below zero means a spare
        while missing == 0 {
            let size = right + 1 - left;
            best = if best == 0 { size } else { best.min(size) };
            let count = want.get_mut(&s[left]).unwrap();
            *count += 1;
            if *count > 0 {
                missing += 1;
            }
            left += 1;
        }
    }
    best as i64
}

#[test]
fn l02b() {
    assert_eq!(shortest_cover("ADOBECODEBANC", "ABC"), 4);
    assert_eq!(shortest_cover("aa", "aa"), 2);
    assert_eq!(shortest_cover("a", "aa"), 0);
    assert_eq!(shortest_cover("xyz", "q"), 0);
    assert_eq!(shortest_cover("bba", "ab"), 2);
}
