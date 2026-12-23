def shortest_path(grid: list[list[int]], breaks: int) -> int:
    raise NotImplementedError

def tests():
    assert shortest_path([[0, 0, 0], [1, 1, 0], [0, 0, 0], [0, 1, 1], [0, 0, 0]], 1) == 6
    assert shortest_path([[0, 1, 1], [1, 1, 1], [1, 0, 0]], 1) == -1
    assert shortest_path([[0]], 0) == 0
    assert shortest_path([[0, 0, 0], [1, 1, 0], [0, 0, 0], [0, 1, 1], [0, 0, 0]], 0) == 10
    assert shortest_path([[0, 1], [1, 0]], 1) == 2

if __name__ == "__main__":
    tests()
    print("ok")
