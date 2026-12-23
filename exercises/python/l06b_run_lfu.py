def run_lfu(capacity: int, ops: list[list[int]]) -> list[int]:
    raise NotImplementedError

def tests():
    assert run_lfu(2, [[1, 1, 10], [1, 2, 20], [0, 1], [1, 3, 30], [0, 2], [0, 3]]) == [10, -1, 30]
    assert run_lfu(2, [[1, 1, 1], [1, 2, 2], [0, 1], [0, 2], [1, 3, 3], [0, 1], [0, 2]]) == [1, 2, -1, 2]
    assert run_lfu(0, [[1, 1, 1], [0, 1]]) == [-1]
    assert run_lfu(1, [[1, 1, 1], [1, 1, 5], [0, 1], [1, 2, 2], [0, 1], [0, 2]]) == [5, -1, 2]
    assert run_lfu(3, []) == []

if __name__ == "__main__":
    tests()
    print("ok")
