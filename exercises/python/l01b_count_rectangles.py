def count_rectangles(grid: list[list[int]], k: int) -> int:
    raise NotImplementedError

def tests():
    assert count_rectangles([[1, 1], [1, 1]], 2) == 4
    assert count_rectangles([[0, 1, 0], [1, 1, 1], [0, 1, 0]], 0) == 4
    assert count_rectangles([[1, -1], [-1, 1]], 0) == 5
    assert count_rectangles([[5]], 5) == 1
    assert count_rectangles([[5]], 0) == 0

if __name__ == "__main__":
    tests()
    print("ok")
