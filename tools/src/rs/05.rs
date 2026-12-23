//@solution
use std::cmp::Reverse;
use std::collections::BinaryHeap;

pub fn merge_k(lists: &[Vec<i32>]) -> Vec<i32> {
    // BinaryHeap is a max-heap, Reverse turns it into a min-heap
    let mut heap: BinaryHeap<_> = lists
        .iter()
        .enumerate()
        .filter(|(_, list)| !list.is_empty())
        .map(|(i, list)| Reverse((list[0], i, 0)))
        .collect();
    let mut out = Vec::new();
    while let Some(Reverse((value, i, j))) = heap.pop() {
        out.push(value);
        if let Some(&next) = lists[i].get(j + 1) {
            heap.push(Reverse((next, i, j + 1)));
        }
    }
    out
}
//@stub
pub fn merge_k(lists: &[Vec<i32>]) -> Vec<i32> {
    todo!()
}
//@end

#[test]
fn l05() {
    assert_eq!(merge_k(&[vec![1, 4, 5], vec![1, 3, 4], vec![2, 6]]), [1, 1, 2, 3, 4, 4, 5, 6]);
    assert_eq!(merge_k(&[vec![], vec![0], vec![]]), [0]);
    assert!(merge_k(&[]).is_empty());
    assert_eq!(merge_k(&[vec![-3, -1], vec![-2]]), [-3, -2, -1]);
}
