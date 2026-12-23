import heapq

def lowest_pass(heights: list[list[int]]) -> int:
    rows, cols = len(heights), len(heights[0])
    heap, seen = [(heights[0][0], 0, 0)], {(0, 0)}
    while True:
        high, r, c = heapq.heappop(heap)
        if (r, c) == (rows - 1, cols - 1):
            return high
        for nr, nc in ((r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)):
            if 0 <= nr < rows and 0 <= nc < cols and (nr, nc) not in seen:
                seen.add((nr, nc))
                heapq.heappush(heap, (max(high, heights[nr][nc]), nr, nc))

def tests():
    assert lowest_pass([[0, 2], [1, 3]]) == 3
    assert lowest_pass([[1, 9, 1], [1, 9, 1], [1, 1, 1]]) == 1
    assert lowest_pass([[5]]) == 5
    assert lowest_pass([[1, 8, 2], [7, 9, 2], [3, 3, 1]]) == 7
    assert lowest_pass([[3, 1], [1, 2]]) == 3

if __name__ == "__main__":
    tests()
    print("ok")
