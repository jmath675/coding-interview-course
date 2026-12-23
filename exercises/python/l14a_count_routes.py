def count_routes(grid: list[list[int]]) -> int:
    raise NotImplementedError

def tests():
    assert count_routes([[0, 0, 0], [0, 1, 0], [0, 0, 0]]) == 2
    assert count_routes([[0, 0], [0, 0]]) == 2
    assert count_routes([[1]]) == 0
    assert count_routes([[0]]) == 1
    assert count_routes([[0, 1], [1, 0]]) == 0

if __name__ == "__main__":
    tests()
    print("ok")
