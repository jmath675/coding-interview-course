def spread_time(grid: list[list[int]]) -> int:
    raise NotImplementedError

def tests():
    assert spread_time([[2, 1, 1], [1, 1, 0], [0, 1, 1]]) == 4
    assert spread_time([[2, 1, 1], [0, 1, 1], [1, 0, 1]]) == -1
    assert spread_time([[0, 2]]) == 0
    assert spread_time([[2, 1, 1, 1, 2]]) == 2
    assert spread_time([[1]]) == -1

if __name__ == "__main__":
    tests()
    print("ok")
