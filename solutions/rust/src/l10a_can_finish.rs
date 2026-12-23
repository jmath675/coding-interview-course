pub fn can_finish(n: i64, deps: &[Vec<i64>]) -> bool {
    let n = n as usize;
    let mut dependents = vec![Vec::new(); n];
    let mut waiting = vec![0; n];
    for d in deps {
        dependents[d[1] as usize].push(d[0] as usize);
        waiting[d[0] as usize] += 1;
    }
    let mut ready: Vec<usize> = (0..n).filter(|&i| waiting[i] == 0).collect();
    let mut done = 0;
    while let Some(task) = ready.pop() {
        done += 1;
        for &t in &dependents[task] {
            waiting[t] -= 1;
            if waiting[t] == 0 {
                ready.push(t);
            }
        }
    }
    done == n
}

#[test]
fn l10a() {
    assert_eq!(can_finish(2, &[vec![1, 0]]), true);
    assert_eq!(can_finish(2, &[vec![1, 0], vec![0, 1]]), false);
    assert_eq!(can_finish(3, &[]), true);
    assert_eq!(can_finish(4, &[vec![1, 0], vec![2, 1], vec![3, 2], vec![1, 3]]), false);
    assert_eq!(can_finish(0, &[]), true);
}
