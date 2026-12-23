def resume_turns(lists: list[list[int]], skip: int, take: int) -> list[int]:
    def read_after(rounds: int) -> int:
        return sum(min(rounds, len(lst)) for lst in lists)

    longest = max(map(len, lists), default=0)
    lo, hi = 0, longest
    while lo < hi:                         # last round that starts at or before skip
        mid = (lo + hi + 1) // 2
        if read_after(mid) <= skip:
            lo = mid
        else:
            hi = mid - 1
    left, out = skip - read_after(lo), []
    for i in range(lo, longest):
        for lst in lists:
            if len(out) == take:
                return out
            if i < len(lst):
                if left > 0:
                    left -= 1
                else:
                    out.append(lst[i])
    return out

def tests():
    assert resume_turns([[1, 2, 3], [4], [5, 6]], 2, 3) == [5, 2, 6]
    assert resume_turns([[1, 2, 3], [4], [5, 6]], 0, 99) == [1, 4, 5, 2, 6, 3]
    assert resume_turns([[1, 2, 3], [4], [5, 6]], 6, 2) == []
    assert resume_turns([], 0, 5) == []
    assert resume_turns([[1, 2, 3, 4], []], 3, 1) == [4]

if __name__ == "__main__":
    tests()
    print("ok")
