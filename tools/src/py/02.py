#@solution
def longest_k_distinct(s: str, k: int) -> int:
    count: dict[str, int] = {}
    left = best = 0
    for right, ch in enumerate(s):
        count[ch] = count.get(ch, 0) + 1
        while len(count) > k:              # shrink until valid again
            out = s[left]
            count[out] -= 1
            if count[out] == 0:
                del count[out]
            left += 1
        best = max(best, right - left + 1)
    return best
#@stub
def longest_k_distinct(s: str, k: int) -> int:
    raise NotImplementedError
#@end

def tests():
    assert longest_k_distinct("eceba", 2) == 3
    assert longest_k_distinct("aa", 1) == 2
    assert longest_k_distinct("abaccc", 2) == 4
    assert longest_k_distinct("abc", 0) == 0
    assert longest_k_distinct("", 3) == 0
