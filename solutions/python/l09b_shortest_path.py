from collections import deque

def shortest_path(grid: list[list[int]], breaks: int) -> int:
    rows, cols = len(grid), len(grid[0])
    most_left = [[-1] * cols for _ in range(rows)]
    most_left[0][0] = breaks
    queue = deque([(0, 0, breaks, 0)])
    while queue:
        r, c, left, steps = queue.popleft()
        if (r, c) == (rows - 1, cols - 1):
            return steps
        for nr, nc in ((r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)):
            if 0 <= nr < rows and 0 <= nc < cols:
                after = left - grid[nr][nc]
                if after > most_left[nr][nc]:
                    most_left[nr][nc] = after
                    queue.append((nr, nc, after, steps + 1))
    return -1

def tests():
    assert shortest_path([[0, 0, 0], [1, 1, 0], [0, 0, 0], [0, 1, 1], [0, 0, 0]], 1) == 6
    assert shortest_path([[0, 1, 1], [1, 1, 1], [1, 0, 0]], 1) == -1
    assert shortest_path([[0]], 0) == 0
    assert shortest_path([[0, 0, 0], [1, 1, 0], [0, 0, 0], [0, 1, 1], [0, 0, 0]], 0) == 10
    assert shortest_path([[0, 1], [1, 0]], 1) == 2

if __name__ == "__main__":
    tests()
    print("ok")
