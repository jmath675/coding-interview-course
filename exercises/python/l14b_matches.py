def matches(text: str, pattern: str) -> bool:
    raise NotImplementedError

def tests():
    assert matches("adceb", "*a*b") == True
    assert matches("cb", "?a") == False
    assert matches("", "*") == True
    assert matches("", "?") == False
    assert matches("acdcb", "a*c?b") == False
    assert matches("aa", "a") == False

if __name__ == "__main__":
    tests()
    print("ok")
