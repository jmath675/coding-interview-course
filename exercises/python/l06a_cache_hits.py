def cache_hits(requests: list[int], capacity: int) -> int:
    raise NotImplementedError

def tests():
    assert cache_hits([1, 2, 1, 3, 2], 2) == 1
    assert cache_hits([1, 1, 1], 1) == 2
    assert cache_hits([1, 2, 3, 1, 2, 3], 3) == 3
    assert cache_hits([1, 1], 0) == 0
    assert cache_hits([], 4) == 0

if __name__ == "__main__":
    tests()
    print("ok")
