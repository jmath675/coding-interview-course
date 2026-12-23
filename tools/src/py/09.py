#@solution
from collections import deque

def spread_time(grid: list[list[int]]) -> int:
    grid = [row[:] for row in grid]
    rows, cols = len(grid), len(grid[0])
    queue, healthy = deque(), 0
    for r in range(rows):
        for c in range(cols):
            if grid[r][c] == 2:
                queue.append((r, c, 0))    # every source starts at minute 0
            elif grid[r][c] == 1:
                healthy += 1
    minutes = 0
    while queue:
        r, c, minutes = queue.popleft()
        for nr, nc in ((r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)):
            if 0 <= nr < rows and 0 <= nc < cols and grid[nr][nc] == 1:
                grid[nr][nc] = 2           # mark when pushed, not when popped
                healthy -= 1
                queue.append((nr, nc, minutes + 1))
    return minutes if healthy == 0 else -1
#@stub
def spread_time(grid: list[list[int]]) -> int:
    raise NotImplementedError
#@end

def tests():
    assert spread_time([[2, 1, 1], [1, 1, 0], [0, 1, 1]]) == 4
    assert spread_time([[2, 1, 1], [0, 1, 1], [1, 0, 1]]) == -1
    assert spread_time([[0, 2]]) == 0
    assert spread_time([[2, 1, 1, 1, 2]]) == 2
    assert spread_time([[1]]) == -1
