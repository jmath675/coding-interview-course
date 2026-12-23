def build_time(times: list[int], deps: list[list[int]]) -> int:
    raise NotImplementedError

def tests():
    assert build_time([3, 2, 4], [[2, 0], [2, 1]]) == 7
    assert build_time([5, 1, 1], [[1, 0], [2, 1]]) == 7
    assert build_time([1, 1], [[0, 1], [1, 0]]) == -1
    assert build_time([4, 9], []) == 9
    assert build_time([], []) == 0

if __name__ == "__main__":
    tests()
    print("ok")
