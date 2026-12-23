def resume_turns(lists: list[list[int]], skip: int, take: int) -> list[int]:
    raise NotImplementedError

def tests():
    assert resume_turns([[1, 2, 3], [4], [5, 6]], 2, 3) == [5, 2, 6]
    assert resume_turns([[1, 2, 3], [4], [5, 6]], 0, 99) == [1, 4, 5, 2, 6, 3]
    assert resume_turns([[1, 2, 3], [4], [5, 6]], 6, 2) == []
    assert resume_turns([], 0, 5) == []
    assert resume_turns([[1, 2, 3, 4], []], 3, 1) == [4]

if __name__ == "__main__":
    tests()
    print("ok")
