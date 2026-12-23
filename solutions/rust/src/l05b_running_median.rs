use std::cmp::Reverse;
use std::collections::BinaryHeap;

pub fn running_median(nums: &[i64]) -> Vec<i64> {
    let mut low = BinaryHeap::new();
    let mut high = BinaryHeap::new();
    let mut out = Vec::new();
    for &x in nums {
        low.push(x);
        high.push(Reverse(low.pop().unwrap()));
        if high.len() > low.len() {
            low.push(high.pop().unwrap().0);
        }
        let a = *low.peek().unwrap();
        let b = if low.len() > high.len() { a } else { high.peek().unwrap().0 };
        out.push(a + b);
    }
    out
}

#[test]
fn l05b() {
    assert_eq!(running_median(&[5, 2, 8]), vec![10, 7, 10]);
    assert_eq!(running_median(&[1, 1, 1, 1]), vec![2, 2, 2, 2]);
    assert_eq!(running_median(&[3]), vec![6]);
    assert_eq!(running_median(&[]), Vec::<i64>::new());
    assert_eq!(running_median(&[4, 3, 2, 1]), vec![8, 7, 6, 5]);
}
