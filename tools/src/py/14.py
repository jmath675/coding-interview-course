#@solution
def edit_distance(a: str, b: str) -> int:
    prev = list(range(len(b) + 1))                 # turning "" into b[:j] takes j inserts
    for i, x in enumerate(a, 1):
        cur = [i]
        for j, y in enumerate(b, 1):
            if x == y:
                cur.append(prev[j - 1])
            else:
                cur.append(1 + min(prev[j],        # delete x
                                   cur[j - 1],     # insert y
                                   prev[j - 1]))   # replace x with y
        prev = cur
    return prev[-1]
#@stub
def edit_distance(a: str, b: str) -> int:
    raise NotImplementedError
#@end

def tests():
    assert edit_distance("horse", "ros") == 3
    assert edit_distance("intention", "execution") == 5
    assert edit_distance("", "abc") == 3
    assert edit_distance("same", "same") == 0
