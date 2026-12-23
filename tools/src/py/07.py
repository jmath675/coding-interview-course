class Tree:
    def __init__(self, left=None, right=None):
        self.left, self.right = left, right

#@solution
def diameter(root: Tree | None) -> int:
    best = 0
    def height(node: Tree | None) -> int:
        nonlocal best
        if node is None:
            return 0
        l, r = height(node.left), height(node.right)
        best = max(best, l + r)        # path that bends at this node
        return 1 + max(l, r)           # path the parent can extend
    height(root)
    return best
#@stub
def diameter(root: Tree | None) -> int:
    raise NotImplementedError
#@end

def tests():
    T = Tree
    assert diameter(None) == 0
    assert diameter(T()) == 0
    assert diameter(T(T(T(), T()), T())) == 3
    # the longest path does not pass through the root
    assert diameter(T(T(T(T(T())), T(None, T(None, T()))))) == 6
