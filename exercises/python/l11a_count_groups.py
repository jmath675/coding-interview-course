def count_groups(n: int, pairs: list[list[int]]) -> int:
    raise NotImplementedError

def tests():
    assert count_groups(5, [[0, 1], [1, 2], [3, 4]]) == 2
    assert count_groups(3, []) == 3
    assert count_groups(3, [[0, 1], [1, 0], [0, 0]]) == 2
    assert count_groups(4, [[0, 1], [2, 3], [1, 2]]) == 1
    assert count_groups(0, []) == 0

if __name__ == "__main__":
    tests()
    print("ok")
