use std::collections::{BTreeSet, BinaryHeap};

pub fn skyline(buildings: &[Vec<i64>]) -> Vec<Vec<i64>> {
    let mut todo = buildings.to_vec();
    todo.sort();
    let edges: BTreeSet<i64> = buildings.iter().flat_map(|b| [b[0], b[1]]).collect();
    let mut out: Vec<Vec<i64>> = Vec::new();
    let mut heap = BinaryHeap::new(); // (height, right edge)
    let mut i = 0;
    for x in edges {
        while i < todo.len() && todo[i][0] <= x {
            heap.push((todo[i][2], todo[i][1]));
            i += 1;
        }
        while heap.peek().is_some_and(|&(_, right)| right <= x) {
            heap.pop();
        }
        let height = heap.peek().map_or(0, |top| top.0);
        if out.last().is_none_or(|last| last[1] != height) {
            out.push(vec![x, height]);
        }
    }
    out
}

#[test]
fn l04b() {
    assert_eq!(skyline(&[vec![2, 9, 10], vec![3, 7, 15], vec![5, 12, 12]]), vec![vec![2, 10], vec![3, 15], vec![7, 12], vec![12, 0]]);
    assert_eq!(skyline(&[vec![0, 2, 3], vec![2, 5, 3]]), vec![vec![0, 3], vec![5, 0]]);
    assert_eq!(skyline(&[vec![1, 3, 4], vec![5, 6, 1]]), vec![vec![1, 4], vec![3, 0], vec![5, 1], vec![6, 0]]);
    assert_eq!(skyline(&[]), Vec::<Vec<i64>>::new());
    assert_eq!(skyline(&[vec![1, 5, 2], vec![1, 5, 7]]), vec![vec![1, 7], vec![5, 0]]);
}
