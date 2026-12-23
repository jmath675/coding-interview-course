//@solution
use std::cmp::Reverse;
use std::collections::BinaryHeap;

pub fn cheapest(
    n: usize, roads: &[(usize, usize, u64)], src: usize, dst: usize, coupons: usize,
) -> Option<u64> {
    let mut adj = vec![Vec::new(); n];
    for &(a, b, cost) in roads {
        adj[a].push((b, cost));
        adj[b].push((a, cost));
    }
    let mut dist = vec![vec![u64::MAX; coupons + 1]; n]; // state = (city, coupons used)
    dist[src][0] = 0;
    let mut heap = BinaryHeap::from([Reverse((0, src, 0))]);
    while let Some(Reverse((d, u, used))) = heap.pop() {
        if u == dst {
            return Some(d);
        }
        if d > dist[u][used] {
            continue; // stale entry
        }
        for &(v, cost) in &adj[u] {
            for (nd, nu) in [(d + cost, used), (d + cost / 2, used + 1)] {
                if nu <= coupons && nd < dist[v][nu] {
                    dist[v][nu] = nd;
                    heap.push(Reverse((nd, v, nu)));
                }
            }
        }
    }
    None
}
//@stub
pub fn cheapest(
    n: usize, roads: &[(usize, usize, u64)], src: usize, dst: usize, coupons: usize,
) -> Option<u64> {
    todo!()
}
//@end

#[test]
fn l12() {
    let roads = [(0, 1, 4), (2, 1, 3), (1, 4, 11), (3, 2, 3), (3, 4, 2)];
    assert_eq!(cheapest(5, &roads, 0, 4, 0), Some(12));
    assert_eq!(cheapest(5, &roads, 0, 4, 1), Some(9));
    assert_eq!(cheapest(5, &roads, 0, 4, 9), Some(5));
    assert_eq!(cheapest(3, &[(0, 1, 5)], 0, 2, 1), None);
    assert_eq!(cheapest(1, &[], 0, 0, 0), Some(0));
}
