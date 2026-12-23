//@solution
struct Dsu {
    parent: Vec<usize>,
    size: Vec<usize>,
    groups: usize,
}

impl Dsu {
    fn new(n: usize) -> Self {
        Self { parent: (0..n).collect(), size: vec![1; n], groups: n }
    }

    fn find(&mut self, mut x: usize) -> usize {
        while self.parent[x] != x {
            self.parent[x] = self.parent[self.parent[x]]; // path halving
            x = self.parent[x];
        }
        x
    }

    fn union(&mut self, a: usize, b: usize) -> bool {
        let (mut a, mut b) = (self.find(a), self.find(b));
        if a == b {
            return false;
        }
        if self.size[a] < self.size[b] {
            std::mem::swap(&mut a, &mut b);
        }
        self.parent[b] = a;
        self.size[a] += self.size[b];
        self.groups -= 1;
        true
    }
}

pub fn fully_connected_at(n: usize, logs: &[(i32, usize, usize)]) -> i32 {
    if n <= 1 {
        return 0;
    }
    let mut logs = logs.to_vec();
    logs.sort_unstable();
    let mut dsu = Dsu::new(n);
    for (t, a, b) in logs {
        if dsu.union(a, b) && dsu.groups == 1 {
            return t;
        }
    }
    -1
}
//@stub
pub fn fully_connected_at(n: usize, logs: &[(i32, usize, usize)]) -> i32 {
    todo!()
}
//@end

#[test]
fn l11() {
    let logs = [(9, 2, 3), (1, 0, 1), (4, 0, 1), (6, 1, 2), (12, 0, 3)];
    assert_eq!(fully_connected_at(4, &logs), 9);
    assert_eq!(fully_connected_at(5, &logs), -1);
    assert_eq!(fully_connected_at(1, &[]), 0);
}
