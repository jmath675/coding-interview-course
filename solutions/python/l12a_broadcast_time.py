import heapq

def broadcast_time(n: int, links: list[list[int]], src: int) -> int:
    adj = [[] for _ in range(n)]
    for a, b, ms in links:
        adj[a].append((b, ms))
    heard: dict[int, int] = {}
    heap = [(0, src)]
    while heap:
        t, u = heapq.heappop(heap)
        if u in heard:
            continue
        heard[u] = t
        for v, ms in adj[u]:
            if v not in heard:
                heapq.heappush(heap, (t + ms, v))
    return max(heard.values()) if len(heard) == n else -1

def tests():
    assert broadcast_time(4, [[1, 0, 1], [1, 2, 1], [2, 3, 1]], 1) == 2
    assert broadcast_time(2, [[0, 1, 5]], 1) == -1
    assert broadcast_time(3, [[0, 1, 10], [0, 2, 1], [2, 1, 2]], 0) == 3
    assert broadcast_time(1, [], 0) == 0
    assert broadcast_time(2, [[0, 1, 5], [0, 1, 3]], 0) == 3

if __name__ == "__main__":
    tests()
    print("ok")
