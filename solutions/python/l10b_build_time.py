def build_time(times: list[int], deps: list[list[int]]) -> int:
    n = len(times)
    dependents = [[] for _ in range(n)]
    waiting, start = [0] * n, [0] * n
    for task, needs in deps:
        dependents[needs].append(task)
        waiting[task] += 1
    ready = [i for i in range(n) if waiting[i] == 0]
    done = finish = 0
    while ready:
        task = ready.pop()
        done += 1
        end = start[task] + times[task]
        finish = max(finish, end)
        for t in dependents[task]:
            start[t] = max(start[t], end)
            waiting[t] -= 1
            if waiting[t] == 0:
                ready.append(t)
    return finish if done == n else -1

def tests():
    assert build_time([3, 2, 4], [[2, 0], [2, 1]]) == 7
    assert build_time([5, 1, 1], [[1, 0], [2, 1]]) == 7
    assert build_time([1, 1], [[0, 1], [1, 0]]) == -1
    assert build_time([4, 9], []) == 9
    assert build_time([], []) == 0

if __name__ == "__main__":
    tests()
    print("ok")
