def islands_over_time(rows: int, cols: int, adds: list[list[int]]) -> list[int]:
    parent: dict[tuple[int, int], tuple[int, int]] = {}
    def find(x):
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x
    islands, out = 0, []
    for r, c in adds:
        if (r, c) not in parent:
            parent[(r, c)] = (r, c)
            islands += 1
            for near in ((r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)):
                if near in parent:
                    a, b = find(near), find((r, c))
                    if a != b:
                        parent[a] = b
                        islands -= 1
        out.append(islands)
    return out

def tests():
    assert islands_over_time(3, 3, [[0, 0], [0, 1], [1, 2], [2, 1]]) == [1, 1, 2, 3]
    assert islands_over_time(3, 3, [[0, 1], [1, 0], [1, 2], [2, 1], [1, 1]]) == [1, 2, 3, 4, 1]
    assert islands_over_time(1, 1, [[0, 0], [0, 0]]) == [1, 1]
    assert islands_over_time(2, 2, []) == []
    assert islands_over_time(1, 3, [[0, 0], [0, 2], [0, 1]]) == [1, 2, 1]

if __name__ == "__main__":
    tests()
    print("ok")
