def shortest_cover(s: str, need: str) -> int:
    raise NotImplementedError

def tests():
    assert shortest_cover("ADOBECODEBANC", "ABC") == 4
    assert shortest_cover("aa", "aa") == 2
    assert shortest_cover("a", "aa") == 0
    assert shortest_cover("xyz", "q") == 0
    assert shortest_cover("bba", "ab") == 2

if __name__ == "__main__":
    tests()
    print("ok")
