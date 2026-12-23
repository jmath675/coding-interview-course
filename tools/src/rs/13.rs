//@solution
pub fn max_profit(jobs: &[(i32, i32, i32)]) -> i32 {
    let mut jobs = jobs.to_vec(); // (start, end, profit)
    jobs.sort_unstable_by_key(|job| job.1);
    let mut dp = vec![0; jobs.len() + 1]; // dp[i]: best using the first i jobs
    for (i, &(start, _, profit)) in jobs.iter().enumerate() {
        let j = jobs[..i].partition_point(|job| job.1 <= start); // done by our start
        dp[i + 1] = dp[i].max(dp[j] + profit); // skip it, or take it
    }
    dp[jobs.len()]
}
//@stub
pub fn max_profit(jobs: &[(i32, i32, i32)]) -> i32 {
    todo!()
}
//@end

#[test]
fn l13() {
    assert_eq!(max_profit(&[(1, 3, 50), (2, 4, 10), (3, 5, 40), (3, 6, 70)]), 120);
    assert_eq!(max_profit(&[(1, 2, 20), (1, 3, 20), (1, 4, 100), (2, 5, 70), (3, 5, 60)]), 100);
    assert_eq!(max_profit(&[(1, 2, 5), (1, 3, 6), (1, 4, 4)]), 6);
    assert_eq!(max_profit(&[]), 0);
}
