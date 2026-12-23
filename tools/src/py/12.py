#@solution
import heapq

def cheapest(n: int, roads: list[tuple[int, int, int]], src: int, dst: int, coupons: int) -> int:
    adj = [[] for _ in range(n)]
    for a, b, cost in roads:
        adj[a].append((b, cost))
        adj[b].append((a, cost))
    INF = float("inf")
    dist = [[INF] * (coupons + 1) for _ in range(n)]   # state = (city, coupons used)
    dist[src][0] = 0
    heap = [(0, src, 0)]
    while heap:
        d, u, used = heapq.heappop(heap)
        if u == dst:
            return d
        if d > dist[u][used]:
            continue                                   # stale entry
        for v, cost in adj[u]:
            options = [(d + cost, used)]
            if used < coupons:
                options.append((d + cost // 2, used + 1))
            for nd, nu in options:
                if nd < dist[v][nu]:
                    dist[v][nu] = nd
                    heapq.heappush(heap, (nd, v, nu))
    return -1
#@stub
def cheapest(n: int, roads: list[tuple[int, int, int]], src: int, dst: int, coupons: int) -> int:
    raise NotImplementedError
#@end

def tests():
    roads = [(0, 1, 4), (2, 1, 3), (1, 4, 11), (3, 2, 3), (3, 4, 2)]
    assert cheapest(5, roads, 0, 4, 0) == 12
    assert cheapest(5, roads, 0, 4, 1) == 9
    assert cheapest(5, roads, 0, 4, 9) == 5
    assert cheapest(3, [(0, 1, 5)], 0, 2, 1) == -1
    assert cheapest(1, [], 0, 0, 0) == 0
