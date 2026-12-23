use std::collections::HashSet;

pub fn pair_exists(nums: &[i64], target: i64) -> bool {
    let mut seen = HashSet::new();
    for &x in nums {
        if seen.contains(&(target - x)) {
            return true;
        }
        seen.insert(x);
    }
    false
}

#[test]
fn l01a() {
    assert_eq!(pair_exists(&[2, 7, 11, 15], 9), true);
    assert_eq!(pair_exists(&[3, 1], 6), false);
    assert_eq!(pair_exists(&[3, 3], 6), true);
    assert_eq!(pair_exists(&[], 0), false);
    assert_eq!(pair_exists(&[-4, 1, 9, 4], 0), true);
}
