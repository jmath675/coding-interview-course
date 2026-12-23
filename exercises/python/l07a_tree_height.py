def tree_height(parents: list[int]) -> int:
    raise NotImplementedError

def tests():
    assert tree_height([-1, 0, 0, 1]) == 3
    assert tree_height([-1]) == 1
    assert tree_height([1, 2, -1]) == 3
    assert tree_height([3, 3, 3, -1]) == 2
    assert tree_height([]) == 0

if __name__ == "__main__":
    tests()
    print("ok")
