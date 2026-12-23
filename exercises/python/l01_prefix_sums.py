def count_subarrays(nums: list[int], k: int) -> int:
    raise NotImplementedError

def tests():
    assert count_subarrays([1, 1, 1], 2) == 2
    assert count_subarrays([3, 4, -7, 1, 3, 3, 1, -4], 7) == 4
    assert count_subarrays([0, 0, 0], 0) == 6
    assert count_subarrays([], 0) == 0

if __name__ == "__main__":
    tests()
    print("ok")
