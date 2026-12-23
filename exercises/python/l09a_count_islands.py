def count_islands(grid: list[list[int]]) -> int:
    raise NotImplementedError

def tests():
    assert count_islands([[1, 1, 0], [0, 0, 0], [0, 1, 1]]) == 2
    assert count_islands([[1, 0], [0, 1]]) == 2
    assert count_islands([[0, 0]]) == 0
    assert count_islands([[1]]) == 1
    assert count_islands([[1, 1, 1], [1, 0, 1], [1, 1, 1]]) == 1

if __name__ == "__main__":
    tests()
    print("ok")
