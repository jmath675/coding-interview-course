def count_rectangles(grid: list[list[int]], k: int) -> int:
    total = 0
    for top in range(len(grid)):
        columns = [0] * len(grid[0])
        for bottom in range(top, len(grid)):
            seen, prefix = {0: 1}, 0
            for c, value in enumerate(grid[bottom]):
                columns[c] += value
                prefix += columns[c]
                total += seen.get(prefix - k, 0)
                seen[prefix] = seen.get(prefix, 0) + 1
    return total

def tests():
    assert count_rectangles([[1, 1], [1, 1]], 2) == 4
    assert count_rectangles([[0, 1, 0], [1, 1, 1], [0, 1, 0]], 0) == 4
    assert count_rectangles([[1, -1], [-1, 1]], 0) == 5
    assert count_rectangles([[5]], 5) == 1
    assert count_rectangles([[5]], 0) == 0

if __name__ == "__main__":
    tests()
    print("ok")
