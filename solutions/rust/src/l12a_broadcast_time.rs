use std::cmp::Reverse;
use std::collections::BinaryHeap;

pub fn broadcast_time(n: i64, links: &[Vec<i64>], src: i64) -> i64 {
    let mut adj = vec![Vec::new(); n as usize];
    for l in links {
        adj[l[0] as usize].push((l[1] as usize, l[2]));
    }
    let mut heard = vec![false; n as usize];
    let mut heap = BinaryHeap::from([Reverse((0, src as usize))]);
    let (mut count, mut last) = (0, 0);
    while let Some(Reverse((t, u))) = heap.pop() {
        if heard[u] {
            continue;
        }
        heard[u] = true;
        count += 1;
        last = t; // times leave the heap in order
        for &(v, ms) in &adj[u] {
            if !heard[v] {
                heap.push(Reverse((t + ms, v)));
            }
        }
    }
    if count == n { last } else { -1 }
}

#[test]
fn l12a() {
    assert_eq!(broadcast_time(4, &[vec![1, 0, 1], vec![1, 2, 1], vec![2, 3, 1]], 1), 2);
    assert_eq!(broadcast_time(2, &[vec![0, 1, 5]], 1), -1);
    assert_eq!(broadcast_time(3, &[vec![0, 1, 10], vec![0, 2, 1], vec![2, 1, 2]], 0), 3);
    assert_eq!(broadcast_time(1, &[], 0), 0);
    assert_eq!(broadcast_time(2, &[vec![0, 1, 5], vec![0, 1, 3]], 0), 3);
}
