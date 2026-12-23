#@solution
def find_words(board: list[str], words: list[str]) -> list[str]:
    root: dict = {}
    for w in words:
        node = root
        for ch in w:
            node = node.setdefault(ch, {})
        node["$"] = w                      # a full word ends here

    grid = [list(row) for row in board]
    rows, cols = len(grid), len(grid[0]) if grid else 0
    found = []

    def walk(r: int, c: int, parent: dict) -> None:
        if not (0 <= r < rows and 0 <= c < cols):
            return
        ch = grid[r][c]
        if ch not in parent:
            return
        node = parent[ch]
        if "$" in node:
            found.append(node.pop("$"))    # pop so we report it once
        grid[r][c] = "#"                   # choose
        for dr, dc in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            walk(r + dr, c + dc, node)     # explore
        grid[r][c] = ch                    # un-choose
        if not node:
            del parent[ch]                 # prune finished branches

    for r in range(rows):
        for c in range(cols):
            walk(r, c, root)
    return sorted(found)
#@stub
def find_words(board: list[str], words: list[str]) -> list[str]:
    raise NotImplementedError
#@end

def tests():
    board = ["oaan", "etae", "ihkr", "iflv"]
    assert find_words(board, ["oath", "pea", "eat", "rain"]) == ["eat", "oath"]
    assert find_words(["ab", "cd"], ["abcb"]) == []
    assert find_words(["aa"], ["a", "aa", "aaa"]) == ["a", "aa"]
    assert find_words([], ["a"]) == []
