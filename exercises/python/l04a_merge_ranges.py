def merge_ranges(ranges: list[list[int]]) -> list[list[int]]:
    raise NotImplementedError

def tests():
    assert merge_ranges([[1, 3], [2, 6], [8, 10]]) == [[1, 6], [8, 10]]
    assert merge_ranges([[4, 5], [1, 4]]) == [[1, 5]]
    assert merge_ranges([[1, 9], [2, 3]]) == [[1, 9]]
    assert merge_ranges([]) == []
    assert merge_ranges([[1, 2], [3, 4]]) == [[1, 2], [3, 4]]

if __name__ == "__main__":
    tests()
    print("ok")
