def fewest_cuts(s: str) -> int:
    n = len(s)
    cuts = list(range(-1, n))              # cuts[i]: answer for the first i characters
    for centre in range(n):
        for lo, hi in ((centre, centre), (centre, centre + 1)):
            while lo >= 0 and hi < n and s[lo] == s[hi]:
                cuts[hi + 1] = min(cuts[hi + 1], cuts[lo] + 1)
                lo, hi = lo - 1, hi + 1
    return max(cuts[n], 0)

def tests():
    assert fewest_cuts("aab") == 1
    assert fewest_cuts("abccba") == 0
    assert fewest_cuts("abcd") == 3
    assert fewest_cuts("") == 0
    assert fewest_cuts("noonabbad") == 2

if __name__ == "__main__":
    tests()
    print("ok")
