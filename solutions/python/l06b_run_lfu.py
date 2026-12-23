from collections import OrderedDict, defaultdict

def run_lfu(capacity: int, ops: list[list[int]]) -> list[int]:
    value: dict[int, int] = {}
    uses: dict[int, int] = {}
    groups: dict[int, OrderedDict] = defaultdict(OrderedDict)   # uses -> keys, oldest first
    least = 0
    out = []

    def touch(key: int) -> None:
        nonlocal least
        n = uses[key]
        del groups[n][key]
        if not groups[n] and least == n:
            least = n + 1
        uses[key] = n + 1
        groups[n + 1][key] = None

    for op, key, *rest in ops:
        if op == 0:
            if key in value:
                touch(key)
            out.append(value.get(key, -1))
        elif key in value:
            value[key] = rest[0]
            touch(key)
        elif capacity > 0:
            if len(value) == capacity:
                old, _ = groups[least].popitem(last=False)
                del value[old], uses[old]
            value[key], uses[key], least = rest[0], 1, 1
            groups[1][key] = None
    return out

def tests():
    assert run_lfu(2, [[1, 1, 10], [1, 2, 20], [0, 1], [1, 3, 30], [0, 2], [0, 3]]) == [10, -1, 30]
    assert run_lfu(2, [[1, 1, 1], [1, 2, 2], [0, 1], [0, 2], [1, 3, 3], [0, 1], [0, 2]]) == [1, 2, -1, 2]
    assert run_lfu(0, [[1, 1, 1], [0, 1]]) == [-1]
    assert run_lfu(1, [[1, 1, 1], [1, 1, 5], [0, 1], [1, 2, 2], [0, 1], [0, 2]]) == [5, -1, 2]
    assert run_lfu(3, []) == []

if __name__ == "__main__":
    tests()
    print("ok")
