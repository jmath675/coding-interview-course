def balanced(text: str) -> bool:
    raise NotImplementedError

def tests():
    assert balanced("a(b[c]{d})") == True
    assert balanced("(]") == False
    assert balanced("((") == False
    assert balanced(")") == False
    assert balanced("") == True
    assert balanced("([)]") == False

if __name__ == "__main__":
    tests()
    print("ok")
