pub fn build_time(times: &[i64], deps: &[Vec<i64>]) -> i64 {
    let n = times.len();
    let mut dependents = vec![Vec::new(); n];
    let mut waiting = vec![0; n];
    let mut start = vec![0; n];
    for d in deps {
        dependents[d[1] as usize].push(d[0] as usize);
        waiting[d[0] as usize] += 1;
    }
    let mut ready: Vec<usize> = (0..n).filter(|&i| waiting[i] == 0).collect();
    let (mut done, mut finish) = (0, 0);
    while let Some(task) = ready.pop() {
        done += 1;
        let end = start[task] + times[task];
        finish = finish.max(end);
        for &t in &dependents[task] {
            start[t] = end.max(start[t]);
            waiting[t] -= 1;
            if waiting[t] == 0 {
                ready.push(t);
            }
        }
    }
    if done == n { finish } else { -1 }
}

#[test]
fn l10b() {
    assert_eq!(build_time(&[3, 2, 4], &[vec![2, 0], vec![2, 1]]), 7);
    assert_eq!(build_time(&[5, 1, 1], &[vec![1, 0], vec![2, 1]]), 7);
    assert_eq!(build_time(&[1, 1], &[vec![0, 1], vec![1, 0]]), -1);
    assert_eq!(build_time(&[4, 9], &[]), 9);
    assert_eq!(build_time(&[], &[]), 0);
}
