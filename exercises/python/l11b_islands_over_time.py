def islands_over_time(rows: int, cols: int, adds: list[list[int]]) -> list[int]:
    raise NotImplementedError

def tests():
    assert islands_over_time(3, 3, [[0, 0], [0, 1], [1, 2], [2, 1]]) == [1, 1, 2, 3]
    assert islands_over_time(3, 3, [[0, 1], [1, 0], [1, 2], [2, 1], [1, 1]]) == [1, 2, 3, 4, 1]
    assert islands_over_time(1, 1, [[0, 0], [0, 0]]) == [1, 1]
    assert islands_over_time(2, 2, []) == []
    assert islands_over_time(1, 3, [[0, 0], [0, 2], [0, 1]]) == [1, 2, 1]

if __name__ == "__main__":
    tests()
    print("ok")
