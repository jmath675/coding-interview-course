#@solution
import heapq

def build_order(n: int, deps: list[tuple[int, int]]) -> list[int] | None:
    dependents = [[] for _ in range(n)]
    waiting = [0] * n
    for task, needs in deps:
        dependents[needs].append(task)
        waiting[task] += 1
    ready = [i for i in range(n) if waiting[i] == 0]   # sorted, so a valid heap
    order = []
    while ready:
        node = heapq.heappop(ready)
        order.append(node)
        for t in dependents[node]:
            waiting[t] -= 1
            if waiting[t] == 0:
                heapq.heappush(ready, t)
    return order if len(order) == n else None          # leftovers mean a cycle
#@stub
def build_order(n: int, deps: list[tuple[int, int]]) -> list[int] | None:
    raise NotImplementedError
#@end

def tests():
    assert build_order(4, [(1, 0), (2, 0), (3, 1), (3, 2)]) == [0, 1, 2, 3]
    assert build_order(3, [(0, 2)]) == [1, 2, 0]
    assert build_order(2, [(0, 1), (1, 0)]) is None
    assert build_order(1, [(0, 0)]) is None
    assert build_order(0, []) == []
