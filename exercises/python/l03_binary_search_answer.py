def min_capacity(weights: list[int], days: int) -> int:
    raise NotImplementedError

def tests():
    assert min_capacity([1, 2, 3, 4, 5, 6, 7, 8, 9, 10], 5) == 15
    assert min_capacity([3, 2, 2, 4, 1, 4], 3) == 6
    assert min_capacity([1, 2, 3, 1, 1], 4) == 3
    assert min_capacity([7], 1) == 7

if __name__ == "__main__":
    tests()
    print("ok")
