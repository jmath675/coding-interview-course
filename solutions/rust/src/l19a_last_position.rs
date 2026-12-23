pub fn last_position(nums: &[i64], x: i64) -> i64 {
    let (mut lo, mut hi) = (0, nums.len());
    while lo < hi {
        // find the first value greater than x
        let mid = lo + (hi - lo) / 2;
        if nums[mid] > x {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }
    if lo > 0 && nums[lo - 1] == x { lo as i64 - 1 } else { -1 }
}

#[test]
fn l19a() {
    assert_eq!(last_position(&[1, 2, 2, 2, 5], 2), 3);
    assert_eq!(last_position(&[5], 5), 0);
    assert_eq!(last_position(&[1, 3], 2), -1);
    assert_eq!(last_position(&[], 1), -1);
    assert_eq!(last_position(&[1, 2, 3], 3), 2);
    assert_eq!(last_position(&[2, 3], 1), -1);
}
