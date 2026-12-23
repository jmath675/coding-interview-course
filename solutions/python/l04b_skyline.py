import heapq

def skyline(buildings: list[list[int]]) -> list[list[int]]:
    todo = sorted(buildings)
    edges = sorted({x for left, right, _ in buildings for x in (left, right)})
    out, heap, i = [], [], 0
    for x in edges:
        while i < len(todo) and todo[i][0] <= x:
            _, right, height = todo[i]
            heapq.heappush(heap, (-height, right))
            i += 1
        while heap and heap[0][1] <= x:
            heapq.heappop(heap)
        height = -heap[0][0] if heap else 0
        if not out or out[-1][1] != height:
            out.append([x, height])
    return out

def tests():
    assert skyline([[2, 9, 10], [3, 7, 15], [5, 12, 12]]) == [[2, 10], [3, 15], [7, 12], [12, 0]]
    assert skyline([[0, 2, 3], [2, 5, 3]]) == [[0, 3], [5, 0]]
    assert skyline([[1, 3, 4], [5, 6, 1]]) == [[1, 4], [3, 0], [5, 1], [6, 0]]
    assert skyline([]) == []
    assert skyline([[1, 5, 2], [1, 5, 7]]) == [[1, 7], [5, 0]]

if __name__ == "__main__":
    tests()
    print("ok")
