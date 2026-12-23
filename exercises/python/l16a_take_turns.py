def take_turns(lists: list[list[int]]) -> list[int]:
    raise NotImplementedError

def tests():
    assert take_turns([[1, 2, 3], [4], [5, 6]]) == [1, 4, 5, 2, 6, 3]
    assert take_turns([[], [7]]) == [7]
    assert take_turns([]) == []
    assert take_turns([[1, 2]]) == [1, 2]
    assert take_turns([[], []]) == []

if __name__ == "__main__":
    tests()
    print("ok")
