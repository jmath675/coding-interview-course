def build_order(n: int, deps: list[tuple[int, int]]) -> list[int] | None:
    raise NotImplementedError

def tests():
    assert build_order(4, [(1, 0), (2, 0), (3, 1), (3, 2)]) == [0, 1, 2, 3]
    assert build_order(3, [(0, 2)]) == [1, 2, 0]
    assert build_order(2, [(0, 1), (1, 0)]) is None
    assert build_order(1, [(0, 0)]) is None
    assert build_order(0, []) == []

if __name__ == "__main__":
    tests()
    print("ok")
