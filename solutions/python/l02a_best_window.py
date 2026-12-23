def best_window(nums: list[int], k: int) -> int:
    window = best = sum(nums[:k])
    for i in range(k, len(nums)):
        window += nums[i] - nums[i - k]
        best = max(best, window)
    return best

def tests():
    assert best_window([2, 1, 5, 1, 3, 2], 3) == 9
    assert best_window([-5, -2, -3], 1) == -2
    assert best_window([4], 1) == 4
    assert best_window([1, 2, 3], 3) == 6
    assert best_window([-1, -1, 5, -9], 2) == 4

if __name__ == "__main__":
    tests()
    print("ok")
