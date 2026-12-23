#@solution
def min_capacity(weights: list[int], days: int) -> int:
    def fits(cap: int) -> bool:
        used, load = 1, 0
        for w in weights:
            if load + w > cap:
                used, load = used + 1, 0
            load += w
        return used <= days

    lo, hi = max(weights), sum(weights)    # hi always works
    while lo < hi:
        mid = (lo + hi) // 2
        if fits(mid):
            hi = mid                       # mid may be the answer, keep it
        else:
            lo = mid + 1
    return lo
#@stub
def min_capacity(weights: list[int], days: int) -> int:
    raise NotImplementedError
#@end

def tests():
    assert min_capacity([1, 2, 3, 4, 5, 6, 7, 8, 9, 10], 5) == 15
    assert min_capacity([3, 2, 2, 4, 1, 4], 3) == 6
    assert min_capacity([1, 2, 3, 1, 1], 4) == 3
    assert min_capacity([7], 1) == 7
