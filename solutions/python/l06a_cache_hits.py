def cache_hits(requests: list[int], capacity: int) -> int:
    cached: list[int] = []                 # oldest first
    hits = 0
    for key in requests:
        if key in cached:
            hits += 1
            cached.remove(key)
        elif len(cached) == capacity:
            if capacity == 0:
                continue
            cached.pop(0)
        cached.append(key)
    return hits

def tests():
    assert cache_hits([1, 2, 1, 3, 2], 2) == 1
    assert cache_hits([1, 1, 1], 1) == 2
    assert cache_hits([1, 2, 3, 1, 2, 3], 3) == 3
    assert cache_hits([1, 1], 0) == 0
    assert cache_hits([], 4) == 0

if __name__ == "__main__":
    tests()
    print("ok")
