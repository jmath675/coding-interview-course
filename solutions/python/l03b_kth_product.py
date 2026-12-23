def kth_product(rows: int, cols: int, k: int) -> int:
    lo, hi = 1, rows * cols
    while lo < hi:
        mid = (lo + hi) // 2
        count = sum(min(mid // i, cols) for i in range(1, rows + 1))
        if count >= k:
            hi = mid
        else:
            lo = mid + 1
    return lo

def tests():
    assert kth_product(3, 3, 5) == 3
    assert kth_product(2, 3, 6) == 6
    assert kth_product(1, 1, 1) == 1
    assert kth_product(4, 5, 10) == 6
    assert kth_product(30000, 30000, 900000000) == 900000000

if __name__ == "__main__":
    tests()
    print("ok")
