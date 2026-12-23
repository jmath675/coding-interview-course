def fully_connected_at(n: int, logs: list[tuple[int, int, int]]) -> int:
    raise NotImplementedError

def tests():
    logs = [(9, 2, 3), (1, 0, 1), (4, 0, 1), (6, 1, 2), (12, 0, 3)]
    assert fully_connected_at(4, logs) == 9
    assert fully_connected_at(5, logs) == -1
    assert fully_connected_at(1, []) == 0

if __name__ == "__main__":
    tests()
    print("ok")
