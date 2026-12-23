use std::collections::HashSet;

pub fn pages_within(links: &[Vec<i64>], start: i64, depth: i64) -> i64 {
    let mut seen = HashSet::from([start]);
    let mut level = vec![start];
    for _ in 0..depth {
        let mut next = Vec::new();
        for page in level {
            for &link in &links[page as usize] {
                if seen.insert(link) {
                    next.push(link);
                }
            }
        }
        if next.is_empty() {
            break;
        }
        level = next;
    }
    seen.len() as i64
}

#[test]
fn l17a() {
    assert_eq!(pages_within(&[vec![1, 2], vec![3], vec![3], vec![0]], 0, 1), 3);
    assert_eq!(pages_within(&[vec![1, 2], vec![3], vec![3], vec![0]], 0, 2), 4);
    assert_eq!(pages_within(&[vec![0]], 0, 5), 1);
    assert_eq!(pages_within(&[vec![1], vec![], vec![1]], 2, 0), 1);
    assert_eq!(pages_within(&[vec![1], vec![2], vec![3], vec![]], 1, 9), 3);
}
