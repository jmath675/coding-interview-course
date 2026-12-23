def count_islands(grid: list[list[int]]) -> int:
    rows, cols = len(grid), len(grid[0])
    seen, islands = set(), 0
    for r in range(rows):
        for c in range(cols):
            if grid[r][c] == 0 or (r, c) in seen:
                continue
            islands += 1
            seen.add((r, c))
            stack = [(r, c)]
            while stack:
                y, x = stack.pop()
                for cell in ((y + 1, x), (y - 1, x), (y, x + 1), (y, x - 1)):
                    if 0 <= cell[0] < rows and 0 <= cell[1] < cols and grid[cell[0]][cell[1]] and cell not in seen:
                        seen.add(cell)
                        stack.append(cell)
    return islands

def tests():
    assert count_islands([[1, 1, 0], [0, 0, 0], [0, 1, 1]]) == 2
    assert count_islands([[1, 0], [0, 1]]) == 2
    assert count_islands([[0, 0]]) == 0
    assert count_islands([[1]]) == 1
    assert count_islands([[1, 1, 1], [1, 0, 1], [1, 1, 1]]) == 1

if __name__ == "__main__":
    tests()
    print("ok")
