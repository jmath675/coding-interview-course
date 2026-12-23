def merge_ranges(ranges: list[list[int]]) -> list[list[int]]:
    out: list[list[int]] = []
    for start, end in sorted(ranges):
        if out and start <= out[-1][1]:
            out[-1][1] = max(out[-1][1], end)
        else:
            out.append([start, end])
    return out

def tests():
    assert merge_ranges([[1, 3], [2, 6], [8, 10]]) == [[1, 6], [8, 10]]
    assert merge_ranges([[4, 5], [1, 4]]) == [[1, 5]]
    assert merge_ranges([[1, 9], [2, 3]]) == [[1, 9]]
    assert merge_ranges([]) == []
    assert merge_ranges([[1, 2], [3, 4]]) == [[1, 2], [3, 4]]

if __name__ == "__main__":
    tests()
    print("ok")
