import heapq

def last_weight(weights: list[int]) -> int:
    heap = [-w for w in weights]
    heapq.heapify(heap)
    while len(heap) > 1:
        a, b = -heapq.heappop(heap), -heapq.heappop(heap)
        if a != b:
            heapq.heappush(heap, b - a)
    return -heap[0] if heap else 0

def tests():
    assert last_weight([2, 7, 4, 1, 8, 1]) == 1
    assert last_weight([3, 3]) == 0
    assert last_weight([5]) == 5
    assert last_weight([]) == 0
    assert last_weight([10, 4, 2]) == 4

if __name__ == "__main__":
    tests()
    print("ok")
