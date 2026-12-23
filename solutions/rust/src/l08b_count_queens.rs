pub fn count_queens(n: i64) -> i64 {
    // each mask has a bit set for every column attacked in this row
    fn place(row: i64, n: i64, cols: u32, left: u32, right: u32) -> i64 {
        if row == n {
            return 1;
        }
        let mut total = 0;
        for c in 0..n {
            let bit = 1 << c;
            if (cols | left | right) & bit == 0 {
                total += place(row + 1, n, cols | bit, (left | bit) << 1, (right | bit) >> 1);
            }
        }
        total
    }
    place(0, n, 0, 0, 0)
}

#[test]
fn l08b() {
    assert_eq!(count_queens(4), 2);
    assert_eq!(count_queens(1), 1);
    assert_eq!(count_queens(2), 0);
    assert_eq!(count_queens(6), 4);
    assert_eq!(count_queens(8), 92);
}
