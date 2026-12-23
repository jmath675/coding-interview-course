def edit_distance(a: str, b: str) -> int:
    raise NotImplementedError

def tests():
    assert edit_distance("horse", "ros") == 3
    assert edit_distance("intention", "execution") == 5
    assert edit_distance("", "abc") == 3
    assert edit_distance("same", "same") == 0

if __name__ == "__main__":
    tests()
    print("ok")
