def longest_k_distinct(s: str, k: int) -> int:
    raise NotImplementedError

def tests():
    assert longest_k_distinct("eceba", 2) == 3
    assert longest_k_distinct("aa", 1) == 2
    assert longest_k_distinct("abaccc", 2) == 4
    assert longest_k_distinct("abc", 0) == 0
    assert longest_k_distinct("", 3) == 0

if __name__ == "__main__":
    tests()
    print("ok")
