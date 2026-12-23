pub fn fewest_cuts(s: &str) -> i64 {
    let s = s.as_bytes();
    let n = s.len();
    let mut cuts: Vec<i64> = (-1..n as i64).collect(); // cuts[i]: answer for the first i bytes
    for centre in 0..n {
        for extra in [0, 1] {
            let mut reach = 0;
            while reach <= centre && centre + extra + reach < n
                && s[centre - reach] == s[centre + extra + reach]
            {
                let (lo, hi) = (centre - reach, centre + extra + reach);
                cuts[hi + 1] = cuts[hi + 1].min(cuts[lo] + 1);
                reach += 1;
            }
        }
    }
    cuts[n].max(0)
}

#[test]
fn l13b() {
    assert_eq!(fewest_cuts("aab"), 1);
    assert_eq!(fewest_cuts("abccba"), 0);
    assert_eq!(fewest_cuts("abcd"), 3);
    assert_eq!(fewest_cuts(""), 0);
    assert_eq!(fewest_cuts("noonabbad"), 2);
}
