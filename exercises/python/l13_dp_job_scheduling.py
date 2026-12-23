def max_profit(jobs: list[tuple[int, int, int]]) -> int:
    raise NotImplementedError

def tests():
    assert max_profit([(1, 3, 50), (2, 4, 10), (3, 5, 40), (3, 6, 70)]) == 120
    assert max_profit([(1, 2, 20), (1, 3, 20), (1, 4, 100), (2, 5, 70), (3, 5, 60)]) == 100
    assert max_profit([(1, 2, 5), (1, 3, 6), (1, 4, 4)]) == 6
    assert max_profit([]) == 0

if __name__ == "__main__":
    tests()
    print("ok")
