//@solution
use std::cmp::Reverse;
use std::collections::BinaryHeap;

pub fn build_order(n: usize, deps: &[(usize, usize)]) -> Option<Vec<usize>> {
    let mut dependents = vec![Vec::new(); n];
    let mut waiting = vec![0; n];
    for &(task, needs) in deps {
        dependents[needs].push(task);
        waiting[task] += 1;
    }
    let mut ready: BinaryHeap<_> = (0..n).filter(|&i| waiting[i] == 0).map(Reverse).collect();
    let mut order = Vec::with_capacity(n);
    while let Some(Reverse(node)) = ready.pop() {
        order.push(node);
        for &t in &dependents[node] {
            waiting[t] -= 1;
            if waiting[t] == 0 {
                ready.push(Reverse(t));
            }
        }
    }
    (order.len() == n).then_some(order) // leftovers mean a cycle
}
//@stub
pub fn build_order(n: usize, deps: &[(usize, usize)]) -> Option<Vec<usize>> {
    todo!()
}
//@end

#[test]
fn l10() {
    assert_eq!(build_order(4, &[(1, 0), (2, 0), (3, 1), (3, 2)]), Some(vec![0, 1, 2, 3]));
    assert_eq!(build_order(3, &[(0, 2)]), Some(vec![1, 2, 0]));
    assert_eq!(build_order(2, &[(0, 1), (1, 0)]), None);
    assert_eq!(build_order(1, &[(0, 0)]), None);
    assert_eq!(build_order(0, &[]), Some(vec![]));
}
