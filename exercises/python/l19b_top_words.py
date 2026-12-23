def top_words(text: str, k: int) -> list[str]:
    words = text.split(" ")
    counts = {}
    for word in words:
        counts[word] = words.count(word)
    ranked = sorted((n, word) for word, n in counts.items())
    ranked.reverse()
    return [ranked[i][1] for i in range(k)]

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
