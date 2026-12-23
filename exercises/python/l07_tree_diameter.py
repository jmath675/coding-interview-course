class Tree:
    def __init__(self, left=None, right=None):
        self.left, self.right = left, right

def diameter(root: Tree | None) -> int:
    raise NotImplementedError

def tests():
    T = Tree
    assert diameter(None) == 0
    assert diameter(T()) == 0
    assert diameter(T(T(T(), T()), T())) == 3
    # the longest path does not pass through the root
    assert diameter(T(T(T(T(T())), T(None, T(None, T()))))) == 6

if __name__ == "__main__":
    tests()
    print("ok")
