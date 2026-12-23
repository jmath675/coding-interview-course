def last_position(nums: list[int], x: int) -> int:
    lo, hi = 0, len(nums) - 1
    while lo < hi:
        mid = (lo + hi) // 2
        if nums[mid] > x:
            hi = mid
        else:
            lo = mid
    return lo - 1

def tests():
    assert last_position([1, 2, 2, 2, 5], 2) == 3
    assert last_position([5], 5) == 0
    assert last_position([1, 3], 2) == -1
    assert last_position([], 1) == -1
    assert last_position([1, 2, 3], 3) == 2
    assert last_position([2, 3], 1) == -1

if __name__ == "__main__":
    tests()
    print("ok")
