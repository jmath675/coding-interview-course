def broadcast_time(n: int, links: list[list[int]], src: int) -> int:
    raise NotImplementedError

def tests():
    assert broadcast_time(4, [[1, 0, 1], [1, 2, 1], [2, 3, 1]], 1) == 2
    assert broadcast_time(2, [[0, 1, 5]], 1) == -1
    assert broadcast_time(3, [[0, 1, 10], [0, 2, 1], [2, 1, 2]], 0) == 3
    assert broadcast_time(1, [], 0) == 0
    assert broadcast_time(2, [[0, 1, 5], [0, 1, 3]], 0) == 3

if __name__ == "__main__":
    tests()
    print("ok")
