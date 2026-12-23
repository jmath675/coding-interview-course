def tree_height(parents: list[int]) -> int:
    children: list[list[int]] = [[] for _ in parents]
    level = []
    for node, parent in enumerate(parents):
        if parent == -1:
            level.append(node)
        else:
            children[parent].append(node)
    height = 0
    while level:
        height += 1
        level = [child for node in level for child in children[node]]
    return height

def tests():
    assert tree_height([-1, 0, 0, 1]) == 3
    assert tree_height([-1]) == 1
    assert tree_height([1, 2, -1]) == 3
    assert tree_height([3, 3, 3, -1]) == 2
    assert tree_height([]) == 0

if __name__ == "__main__":
    tests()
    print("ok")
