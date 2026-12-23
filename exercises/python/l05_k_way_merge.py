def merge_k(lists: list[list[int]]) -> list[int]:
    raise NotImplementedError

def tests():
    assert merge_k([[1, 4, 5], [1, 3, 4], [2, 6]]) == [1, 1, 2, 3, 4, 4, 5, 6]
    assert merge_k([[], [0], []]) == [0]
    assert merge_k([]) == []
    assert merge_k([[-3, -1], [-2]]) == [-3, -2, -1]

if __name__ == "__main__":
    tests()
    print("ok")
