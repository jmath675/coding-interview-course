//@solution
use std::collections::HashMap;

pub fn count_subarrays(nums: &[i64], k: i64) -> i64 {
    let mut seen = HashMap::from([(0, 1)]); // prefix sum -> times seen
    let (mut prefix, mut total) = (0, 0);
    for &x in nums {
        prefix += x;
        total += seen.get(&(prefix - k)).copied().unwrap_or(0);
        *seen.entry(prefix).or_insert(0) += 1; // insert after the query
    }
    total
}
//@stub
pub fn count_subarrays(nums: &[i64], k: i64) -> i64 {
    todo!()
}
//@end

#[test]
fn l01() {
    assert_eq!(count_subarrays(&[1, 1, 1], 2), 2);
    assert_eq!(count_subarrays(&[3, 4, -7, 1, 3, 3, 1, -4], 7), 4);
    assert_eq!(count_subarrays(&[0, 0, 0], 0), 6);
    assert_eq!(count_subarrays(&[], 0), 0);
}
