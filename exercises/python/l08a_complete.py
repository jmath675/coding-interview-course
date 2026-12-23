def complete(words: list[str], prefix: str) -> list[str]:
    raise NotImplementedError

def tests():
    assert complete(["car", "cat", "dog", "cab", "care"], "ca") == ["cab", "car", "care"]
    assert complete(["dog"], "cat") == []
    assert complete(["a", "a", "ab"], "a") == ["a", "ab"]
    assert complete([], "x") == []
    assert complete(["b", "a"], "") == ["a", "b"]

if __name__ == "__main__":
    tests()
    print("ok")
