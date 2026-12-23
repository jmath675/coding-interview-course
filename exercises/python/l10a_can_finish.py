def can_finish(n: int, deps: list[list[int]]) -> bool:
    raise NotImplementedError

def tests():
    assert can_finish(2, [[1, 0]]) == True
    assert can_finish(2, [[1, 0], [0, 1]]) == False
    assert can_finish(3, []) == True
    assert can_finish(4, [[1, 0], [2, 1], [3, 2], [1, 3]]) == False
    assert can_finish(0, []) == True

if __name__ == "__main__":
    tests()
    print("ok")
