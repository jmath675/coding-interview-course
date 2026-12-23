pub fn best_loot(amounts: &[i64]) -> i64 {
    let (mut before, mut best) = (0, 0);
    for &x in amounts {
        (before, best) = (best, best.max(before + x));
    }
    best
}

#[test]
fn l13a() {
    assert_eq!(best_loot(&[2, 7, 9, 3, 1]), 12);
    assert_eq!(best_loot(&[2, 1, 1, 2]), 4);
    assert_eq!(best_loot(&[5]), 5);
    assert_eq!(best_loot(&[]), 0);
    assert_eq!(best_loot(&[4, 10, 3]), 10);
}
