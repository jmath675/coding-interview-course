def cheapest(n: int, roads: list[tuple[int, int, int]], src: int, dst: int, coupons: int) -> int:
    raise NotImplementedError

def tests():
    roads = [(0, 1, 4), (2, 1, 3), (1, 4, 11), (3, 2, 3), (3, 4, 2)]
    assert cheapest(5, roads, 0, 4, 0) == 12
    assert cheapest(5, roads, 0, 4, 1) == 9
    assert cheapest(5, roads, 0, 4, 9) == 5
    assert cheapest(3, [(0, 1, 5)], 0, 2, 1) == -1
    assert cheapest(1, [], 0, 0, 0) == 0

if __name__ == "__main__":
    tests()
    print("ok")
