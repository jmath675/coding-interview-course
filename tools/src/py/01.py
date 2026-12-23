#@solution
def count_subarrays(nums: list[int], k: int) -> int:
    seen = {0: 1}              # prefix sum -> how many times we have seen it
    prefix = total = 0
    for x in nums:
        prefix += x
        total += seen.get(prefix - k, 0)   # query before insert
        seen[prefix] = seen.get(prefix, 0) + 1
    return total
#@stub
def count_subarrays(nums: list[int], k: int) -> int:
    raise NotImplementedError
#@end

def tests():
    assert count_subarrays([1, 1, 1], 2) == 2
    assert count_subarrays([3, 4, -7, 1, 3, 3, 1, -4], 7) == 4
    assert count_subarrays([0, 0, 0], 0) == 6
    assert count_subarrays([], 0) == 0
