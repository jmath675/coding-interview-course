from collections import Counter

def top_words(text: str, k: int) -> list[str]:
    counts = Counter(text.lower().split())
    return sorted(counts, key=lambda w: (-counts[w], w))[:k]

def tests():
    assert top_words("the cat the dog", 2) == ["the", "cat"]
    assert top_words("b a", 2) == ["a", "b"]
    assert top_words("The the  THE end", 1) == ["the"]
    assert top_words("one", 5) == ["one"]
    assert top_words("", 3) == []
    assert top_words("x  y  x", 3) == ["x", "y"]

if __name__ == "__main__":
    tests()
    print("ok")
