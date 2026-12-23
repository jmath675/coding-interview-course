def fewest_cuts(s: str) -> int:
    raise NotImplementedError

def tests():
    assert fewest_cuts("aab") == 1
    assert fewest_cuts("abccba") == 0
    assert fewest_cuts("abcd") == 3
    assert fewest_cuts("") == 0
    assert fewest_cuts("noonabbad") == 2

if __name__ == "__main__":
    tests()
    print("ok")
