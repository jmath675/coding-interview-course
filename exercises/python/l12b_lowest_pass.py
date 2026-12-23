def lowest_pass(heights: list[list[int]]) -> int:
    raise NotImplementedError

def tests():
    assert lowest_pass([[0, 2], [1, 3]]) == 3
    assert lowest_pass([[1, 9, 1], [1, 9, 1], [1, 1, 1]]) == 1
    assert lowest_pass([[5]]) == 5
    assert lowest_pass([[1, 8, 2], [7, 9, 2], [3, 3, 1]]) == 7
    assert lowest_pass([[3, 1], [1, 2]]) == 3

if __name__ == "__main__":
    tests()
    print("ok")
