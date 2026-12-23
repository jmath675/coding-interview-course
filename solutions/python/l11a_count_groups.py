def count_groups(n: int, pairs: list[list[int]]) -> int:
    parent = list(range(n))
    def find(x: int) -> int:
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x
    groups = n
    for a, b in pairs:
        a, b = find(a), find(b)
        if a != b:
            parent[a] = b
            groups -= 1
    return groups

def tests():
    assert count_groups(5, [[0, 1], [1, 2], [3, 4]]) == 2
    assert count_groups(3, []) == 3
    assert count_groups(3, [[0, 1], [1, 0], [0, 0]]) == 2
    assert count_groups(4, [[0, 1], [2, 3], [1, 2]]) == 1
    assert count_groups(0, []) == 0

if __name__ == "__main__":
    tests()
    print("ok")
