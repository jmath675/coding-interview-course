#@solution
class DSU:
    def __init__(self, n: int):
        self.parent = list(range(n))
        self.size = [1] * n
        self.groups = n

    def find(self, x: int) -> int:
        while self.parent[x] != x:
            self.parent[x] = self.parent[self.parent[x]]   # path halving
            x = self.parent[x]
        return x

    def union(self, a: int, b: int) -> bool:
        a, b = self.find(a), self.find(b)
        if a == b:
            return False
        if self.size[a] < self.size[b]:
            a, b = b, a
        self.parent[b] = a
        self.size[a] += self.size[b]
        self.groups -= 1
        return True

def fully_connected_at(n: int, logs: list[tuple[int, int, int]]) -> int:
    if n <= 1:
        return 0
    dsu = DSU(n)
    for t, a, b in sorted(logs):
        if dsu.union(a, b) and dsu.groups == 1:
            return t
    return -1
#@stub
def fully_connected_at(n: int, logs: list[tuple[int, int, int]]) -> int:
    raise NotImplementedError
#@end

def tests():
    logs = [(9, 2, 3), (1, 0, 1), (4, 0, 1), (6, 1, 2), (12, 0, 3)]
    assert fully_connected_at(4, logs) == 9
    assert fully_connected_at(5, logs) == -1
    assert fully_connected_at(1, []) == 0
