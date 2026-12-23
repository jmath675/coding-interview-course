def pages_within(links: list[list[int]], start: int, depth: int) -> int:
    raise NotImplementedError

def tests():
    assert pages_within([[1, 2], [3], [3], [0]], 0, 1) == 3
    assert pages_within([[1, 2], [3], [3], [0]], 0, 2) == 4
    assert pages_within([[0]], 0, 5) == 1
    assert pages_within([[1], [], [1]], 2, 0) == 1
    assert pages_within([[1], [2], [3], []], 1, 9) == 3

if __name__ == "__main__":
    tests()
    print("ok")
