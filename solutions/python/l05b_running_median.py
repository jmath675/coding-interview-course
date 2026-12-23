import heapq

def running_median(nums: list[int]) -> list[int]:
    low, high, out = [], [], []            # low holds negated values
    for x in nums:
        heapq.heappush(low, -x)
        heapq.heappush(high, -heapq.heappop(low))
        if len(high) > len(low):
            heapq.heappush(low, -heapq.heappop(high))
        out.append(-2 * low[0] if len(low) > len(high) else high[0] - low[0])
    return out

def tests():
    assert running_median([5, 2, 8]) == [10, 7, 10]
    assert running_median([1, 1, 1, 1]) == [2, 2, 2, 2]
    assert running_median([3]) == [6]
    assert running_median([]) == []
    assert running_median([4, 3, 2, 1]) == [8, 7, 6, 5]

if __name__ == "__main__":
    tests()
    print("ok")
