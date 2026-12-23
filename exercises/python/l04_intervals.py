def min_rooms(meetings: list[tuple[int, int]]) -> int:
    raise NotImplementedError

def tests():
    assert min_rooms([(0, 30), (5, 10), (15, 20)]) == 2
    assert min_rooms([(7, 10), (2, 4)]) == 1
    assert min_rooms([(1, 5), (5, 9)]) == 1
    assert min_rooms([(1, 4), (2, 5), (3, 6)]) == 3
    assert min_rooms([]) == 0

if __name__ == "__main__":
    tests()
    print("ok")
