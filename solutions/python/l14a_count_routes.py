def count_routes(grid: list[list[int]]) -> int:
    routes = [1] + [0] * (len(grid[0]) - 1)
    for row in grid:
        for c, blocked in enumerate(row):
            if blocked:
                routes[c] = 0
            elif c > 0:
                routes[c] += routes[c - 1]
    return routes[-1]

def tests():
    assert count_routes([[0, 0, 0], [0, 1, 0], [0, 0, 0]]) == 2
    assert count_routes([[0, 0], [0, 0]]) == 2
    assert count_routes([[1]]) == 0
    assert count_routes([[0]]) == 1
    assert count_routes([[0, 1], [1, 0]]) == 0

if __name__ == "__main__":
    tests()
    print("ok")
