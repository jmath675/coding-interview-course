def count_queens(n: int) -> int:
    raise NotImplementedError

def tests():
    assert count_queens(4) == 2
    assert count_queens(1) == 1
    assert count_queens(2) == 0
    assert count_queens(6) == 4
    assert count_queens(8) == 92

if __name__ == "__main__":
    tests()
    print("ok")
