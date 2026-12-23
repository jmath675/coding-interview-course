def can_finish(n: int, deps: list[list[int]]) -> bool:
    dependents = [[] for _ in range(n)]
    waiting = [0] * n
    for task, needs in deps:
        dependents[needs].append(task)
        waiting[task] += 1
    ready = [i for i in range(n) if waiting[i] == 0]
    for task in ready:                     # the list grows while we walk it
        for t in dependents[task]:
            waiting[t] -= 1
            if waiting[t] == 0:
                ready.append(t)
    return len(ready) == n

def tests():
    assert can_finish(2, [[1, 0]]) == True
    assert can_finish(2, [[1, 0], [0, 1]]) == False
    assert can_finish(3, []) == True
    assert can_finish(4, [[1, 0], [2, 1], [3, 2], [1, 3]]) == False
    assert can_finish(0, []) == True

if __name__ == "__main__":
    tests()
    print("ok")
