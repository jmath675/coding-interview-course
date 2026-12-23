def find_words(board: list[str], words: list[str]) -> list[str]:
    raise NotImplementedError

def tests():
    board = ["oaan", "etae", "ihkr", "iflv"]
    assert find_words(board, ["oath", "pea", "eat", "rain"]) == ["eat", "oath"]
    assert find_words(["ab", "cd"], ["abcb"]) == []
    assert find_words(["aa"], ["a", "aa", "aaa"]) == ["a", "aa"]
    assert find_words([], ["a"]) == []

if __name__ == "__main__":
    tests()
    print("ok")
