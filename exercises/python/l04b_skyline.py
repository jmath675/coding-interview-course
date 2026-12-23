def skyline(buildings: list[list[int]]) -> list[list[int]]:
    raise NotImplementedError

def tests():
    assert skyline([[2, 9, 10], [3, 7, 15], [5, 12, 12]]) == [[2, 10], [3, 15], [7, 12], [12, 0]]
    assert skyline([[0, 2, 3], [2, 5, 3]]) == [[0, 3], [5, 0]]
    assert skyline([[1, 3, 4], [5, 6, 1]]) == [[1, 4], [3, 0], [5, 1], [6, 0]]
    assert skyline([]) == []
    assert skyline([[1, 5, 2], [1, 5, 7]]) == [[1, 7], [5, 0]]

if __name__ == "__main__":
    tests()
    print("ok")
