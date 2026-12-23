def shortest_cover(s: str, need: str) -> int:
    want: dict[str, int] = {}
    for ch in need:
        want[ch] = want.get(ch, 0) + 1
    missing, left, best = len(need), 0, 0
    for right, ch in enumerate(s):
        if want.get(ch, 0) > 0:
            missing -= 1
        want[ch] = want.get(ch, 0) - 1        # below zero means a spare
        while missing == 0:
            size = right - left + 1
            best = size if best == 0 else min(best, size)
            want[s[left]] += 1
            if want[s[left]] > 0:
                missing += 1
            left += 1
    return best

def tests():
    assert shortest_cover("ADOBECODEBANC", "ABC") == 4
    assert shortest_cover("aa", "aa") == 2
    assert shortest_cover("a", "aa") == 0
    assert shortest_cover("xyz", "q") == 0
    assert shortest_cover("bba", "ab") == 2

if __name__ == "__main__":
    tests()
    print("ok")
