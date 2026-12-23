def count_queens(n: int) -> int:
    cols, up, down = set(), set(), set()
    def place(r: int) -> int:
        if r == n:
            return 1
        total = 0
        for c in range(n):
            if c in cols or r + c in up or r - c in down:
                continue
            cols.add(c); up.add(r + c); down.add(r - c)
            total += place(r + 1)
            cols.remove(c); up.remove(r + c); down.remove(r - c)
        return total
    return place(0)

def tests():
    assert count_queens(4) == 2
    assert count_queens(1) == 1
    assert count_queens(2) == 0
    assert count_queens(6) == 4
    assert count_queens(8) == 92

if __name__ == "__main__":
    tests()
    print("ok")
