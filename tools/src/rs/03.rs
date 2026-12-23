//@solution
pub fn min_capacity(weights: &[u64], days: usize) -> u64 {
    let fits = |cap: u64| {
        let (mut used, mut load) = (1, 0);
        for &w in weights {
            if load + w > cap {
                used += 1;
                load = 0;
            }
            load += w;
        }
        used <= days
    };
    let mut lo = *weights.iter().max().unwrap();
    let mut hi = weights.iter().sum(); // hi always works
    while lo < hi {
        let mid = lo + (hi - lo) / 2;
        if fits(mid) {
            hi = mid; // mid may be the answer, keep it
        } else {
            lo = mid + 1;
        }
    }
    lo
}
//@stub
pub fn min_capacity(weights: &[u64], days: usize) -> u64 {
    todo!()
}
//@end

#[test]
fn l03() {
    assert_eq!(min_capacity(&[1, 2, 3, 4, 5, 6, 7, 8, 9, 10], 5), 15);
    assert_eq!(min_capacity(&[3, 2, 2, 4, 1, 4], 3), 6);
    assert_eq!(min_capacity(&[1, 2, 3, 1, 1], 4), 3);
    assert_eq!(min_capacity(&[7], 1), 7);
}
