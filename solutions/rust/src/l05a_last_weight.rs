use std::collections::BinaryHeap;

pub fn last_weight(weights: &[i64]) -> i64 {
    let mut heap: BinaryHeap<i64> = weights.iter().copied().collect();
    while heap.len() > 1 {
        let (a, b) = (heap.pop().unwrap(), heap.pop().unwrap());
        if a != b {
            heap.push(a - b);
        }
    }
    heap.pop().unwrap_or(0)
}

#[test]
fn l05a() {
    assert_eq!(last_weight(&[2, 7, 4, 1, 8, 1]), 1);
    assert_eq!(last_weight(&[3, 3]), 0);
    assert_eq!(last_weight(&[5]), 5);
    assert_eq!(last_weight(&[]), 0);
    assert_eq!(last_weight(&[10, 4, 2]), 4);
}
