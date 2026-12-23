def last_position(nums: list[int], x: int) -> int:
    lo, hi = 0, len(nums)
    while lo < hi:                         # find the first value greater than x
        mid = (lo + hi) // 2
        if nums[mid] > x:
            hi = mid
        else:
            lo = mid + 1
    return lo - 1 if lo > 0 and nums[lo - 1] == x else -1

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
