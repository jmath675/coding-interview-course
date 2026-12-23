def first_at_least(nums: list[int], x: int) -> int:
    raise NotImplementedError

def tests():
    assert first_at_least([1, 3, 3, 7], 3) == 1
    assert first_at_least([1, 3, 3, 7], 4) == 3
    assert first_at_least([1, 3, 3, 7], 9) == 4
    assert first_at_least([1, 3, 3, 7], 0) == 0
    assert first_at_least([], 5) == 0

if __name__ == "__main__":
    tests()
    print("ok")
