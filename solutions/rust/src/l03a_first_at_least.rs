pub fn first_at_least(nums: &[i64], x: i64) -> i64 {
    let (mut lo, mut hi) = (0, nums.len());
    while lo < hi {
        let mid = lo + (hi - lo) / 2;
        if nums[mid] >= x {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }
    lo as i64
}

#[test]
fn l03a() {
    assert_eq!(first_at_least(&[1, 3, 3, 7], 3), 1);
    assert_eq!(first_at_least(&[1, 3, 3, 7], 4), 3);
    assert_eq!(first_at_least(&[1, 3, 3, 7], 9), 4);
    assert_eq!(first_at_least(&[1, 3, 3, 7], 0), 0);
    assert_eq!(first_at_least(&[], 5), 0);
}
