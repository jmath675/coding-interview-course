def balanced(text: str) -> bool:
    pairs = {")": "(", "]": "[", "}": "{"}
    stack = []
    for ch in text:
        if ch in "([{":
            stack.append(ch)
        elif ch in pairs and (not stack or stack.pop() != pairs[ch]):
            return False
    return not stack

def tests():
    assert balanced("a(b[c]{d})") == True
    assert balanced("(]") == False
    assert balanced("((") == False
    assert balanced(")") == False
    assert balanced("") == True
    assert balanced("([)]") == False

if __name__ == "__main__":
    tests()
    print("ok")
