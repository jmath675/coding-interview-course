pub fn crawl_time(links: &[Vec<i64>], ms: &[i64], workers: i64) -> i64 {
    todo!()
}

#[test]
fn l17b() {
    assert_eq!(crawl_time(&[vec![1, 2], vec![], vec![]], &[10, 20, 30], 2), 40);
    assert_eq!(crawl_time(&[vec![1, 2], vec![], vec![]], &[10, 20, 30], 1), 60);
    assert_eq!(crawl_time(&[vec![]], &[7], 3), 7);
    assert_eq!(crawl_time(&[vec![1, 2, 3], vec![4], vec![], vec![], vec![]], &[1, 5, 5, 1, 5], 2), 11);
    assert_eq!(crawl_time(&[vec![1], vec![0]], &[2, 3], 4), 5);
}
