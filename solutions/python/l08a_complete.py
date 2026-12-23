from bisect import bisect_left

def complete(words: list[str], prefix: str) -> list[str]:
    ordered = sorted(set(words))
    i = bisect_left(ordered, prefix)
    return [w for w in ordered[i:i + 3] if w.startswith(prefix)]

def tests():
    assert complete(["car", "cat", "dog", "cab", "care"], "ca") == ["cab", "car", "care"]
    assert complete(["dog"], "cat") == []
    assert complete(["a", "a", "ab"], "a") == ["a", "ab"]
    assert complete([], "x") == []
    assert complete(["b", "a"], "") == ["a", "b"]

if __name__ == "__main__":
    tests()
    print("ok")
