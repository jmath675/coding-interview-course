def running_median(nums: list[int]) -> list[int]:
    raise NotImplementedError

def tests():
    assert running_median([5, 2, 8]) == [10, 7, 10]
    assert running_median([1, 1, 1, 1]) == [2, 2, 2, 2]
    assert running_median([3]) == [6]
    assert running_median([]) == []
    assert running_median([4, 3, 2, 1]) == [8, 7, 6, 5]

if __name__ == "__main__":
    tests()
    print("ok")
