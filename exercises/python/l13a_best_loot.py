def best_loot(amounts: list[int]) -> int:
    raise NotImplementedError

def tests():
    assert best_loot([2, 7, 9, 3, 1]) == 12
    assert best_loot([2, 1, 1, 2]) == 4
    assert best_loot([5]) == 5
    assert best_loot([]) == 0
    assert best_loot([4, 10, 3]) == 10

if __name__ == "__main__":
    tests()
    print("ok")
