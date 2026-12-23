def matches(text: str, pattern: str) -> bool:
    row = [True]                           # row[j]: "" against pattern[:j]
    for p in pattern:
        row.append(row[-1] and p == "*")
    for ch in text:
        new = [False]
        for j, p in enumerate(pattern, 1):
            if p == "*":
                new.append(new[j - 1] or row[j])
            else:
                new.append(row[j - 1] and p in ("?", ch))
        row = new
    return row[-1]

def tests():
    assert matches("adceb", "*a*b") == True
    assert matches("cb", "?a") == False
    assert matches("", "*") == True
    assert matches("", "?") == False
    assert matches("acdcb", "a*c?b") == False
    assert matches("aa", "a") == False

if __name__ == "__main__":
    tests()
    print("ok")
