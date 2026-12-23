use std::cmp::Reverse;
use std::collections::{BinaryHeap, HashSet, VecDeque};

pub fn crawl_time(links: &[Vec<i64>], ms: &[i64], workers: i64) -> i64 {
    let mut found = VecDeque::from([0]);
    let mut seen = HashSet::from([0]);
    let mut running = BinaryHeap::new(); // Reverse((end time, page))
    let mut now = 0;
    while !found.is_empty() || !running.is_empty() {
        while running.len() < workers as usize {
            let Some(page) = found.pop_front() else { break };
            running.push(Reverse((now + ms[page as usize], page)));
        }
        now = running.peek().unwrap().0.0;
        while running.peek().is_some_and(|r| r.0.0 == now) {
            let page = running.pop().unwrap().0.1;
            for &link in &links[page as usize] {
                if seen.insert(link) {
                    found.push_back(link);
                }
            }
        }
    }
    now
}

#[test]
fn l17b() {
    assert_eq!(crawl_time(&[vec![1, 2], vec![], vec![]], &[10, 20, 30], 2), 40);
    assert_eq!(crawl_time(&[vec![1, 2], vec![], vec![]], &[10, 20, 30], 1), 60);
    assert_eq!(crawl_time(&[vec![]], &[7], 3), 7);
    assert_eq!(crawl_time(&[vec![1, 2, 3], vec![4], vec![], vec![], vec![]], &[1, 5, 5, 1, 5], 2), 11);
    assert_eq!(crawl_time(&[vec![1], vec![0]], &[2, 3], 4), 5);
}
