#@solution
import heapq

def merge_k(lists: list[list[int]]) -> list[int]:
    heap = [(lst[0], i, 0) for i, lst in enumerate(lists) if lst]
    heapq.heapify(heap)
    out = []
    while heap:
        value, i, j = heapq.heappop(heap)
        out.append(value)
        if j + 1 < len(lists[i]):
            heapq.heappush(heap, (lists[i][j + 1], i, j + 1))
    return out
#@stub
def merge_k(lists: list[list[int]]) -> list[int]:
    raise NotImplementedError
#@end

def tests():
    assert merge_k([[1, 4, 5], [1, 3, 4], [2, 6]]) == [1, 1, 2, 3, 4, 4, 5, 6]
    assert merge_k([[], [0], []]) == [0]
    assert merge_k([]) == []
    assert merge_k([[-3, -1], [-2]]) == [-3, -2, -1]
