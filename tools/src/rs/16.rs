//@solution
pub struct ListsIterator<'a> {
    lists: &'a [Vec<i32>],
    i: usize, // (i, j) is the next item to look at
    j: usize,
}

impl<'a> ListsIterator<'a> {
    pub fn new(lists: &'a [Vec<i32>]) -> Self {
        Self { lists, i: 0, j: 0 }
    }
    pub fn state(&self) -> (usize, usize) {
        (self.i, self.j)
    }
    pub fn restore(&mut self, state: (usize, usize)) {
        (self.i, self.j) = state;
    }
}

impl Iterator for ListsIterator<'_> {
    type Item = i32;
    fn next(&mut self) -> Option<i32> {
        while self.j >= self.lists.get(self.i)?.len() {
            self.i += 1; // skip finished and empty lists
            self.j = 0;
        }
        self.j += 1;
        Some(self.lists[self.i][self.j - 1])
    }
}
//@stub
pub struct ListsIterator<'a> {
    lists: &'a [Vec<i32>],
}

impl<'a> ListsIterator<'a> {
    pub fn new(lists: &'a [Vec<i32>]) -> Self {
        todo!()
    }
    pub fn state(&self) -> (usize, usize) {
        todo!()
    }
    pub fn restore(&mut self, state: (usize, usize)) {
        todo!()
    }
}

impl Iterator for ListsIterator<'_> {
    type Item = i32;
    fn next(&mut self) -> Option<i32> {
        todo!()
    }
}
//@end

#[test]
fn l16() {
    let data = [vec![], vec![1, 2], vec![], vec![], vec![3], vec![]];
    let full = [Some(1), Some(2), Some(3), None, None];
    // resume from every possible point and compare with an uninterrupted run
    for stop in 0..=full.len() {
        let mut it = ListsIterator::new(&data);
        let mut got: Vec<_> = (0..stop).map(|_| it.next()).collect();
        let saved = it.state();
        it.next(); // moving on must not change the saved state
        let mut fresh = ListsIterator::new(&data);
        fresh.restore(saved);
        got.extend((stop..full.len()).map(|_| fresh.next()));
        assert_eq!(got, full);
    }
    assert_eq!(ListsIterator::new(&[]).next(), None);
}
