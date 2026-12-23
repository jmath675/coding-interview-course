def heaviest_path(values: list[int], left: list[int], right: list[int]) -> int:
    best = values[0]
    def down(i: int) -> int:
        nonlocal best
        if i == -1:
            return 0
        l, r = max(0, down(left[i])), max(0, down(right[i]))
        best = max(best, values[i] + l + r)
        return values[i] + max(l, r)
    down(0)
    return best

def tests():
    assert heaviest_path([1, 2, 3], [1, -1, -1], [2, -1, -1]) == 6
    assert heaviest_path([-10, 9, 20, 15, 7], [1, -1, 3, -1, -1], [2, -1, 4, -1, -1]) == 42
    assert heaviest_path([-3], [-1], [-1]) == -3
    assert heaviest_path([2, -1], [1, -1], [-1, -1]) == 2
    assert heaviest_path([-2, -5, -1], [1, -1, -1], [2, -1, -1]) == -1

if __name__ == "__main__":
    tests()
    print("ok")
