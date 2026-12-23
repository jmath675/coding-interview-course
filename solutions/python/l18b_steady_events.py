def steady_events(samples: list[str], n: int) -> list[str]:
    events: list[str] = []
    prev: list[str] = []
    seen: list[int] = []                   # samples in a row, one per open frame
    for line in samples:
        ts, *stack = line.split()
        same = 0
        while same < min(len(prev), len(stack)) and prev[same] == stack[same]:
            same += 1
        for i in reversed(range(same, len(prev))):
            if seen[i] >= n:
                events.append(f"end {ts} {prev[i]}")
        seen = [count + 1 for count in seen[:same]] + [1] * (len(stack) - same)
        for name, count in zip(stack, seen):
            if count == n:
                events.append(f"start {ts} {name}")
        prev = stack
    return events

def tests():
    assert steady_events(["1 main", "2 main f", "3 main f g", "4 main"], 2) == ["start 2 main", "start 3 f", "end 4 f"]
    assert steady_events(["1 main", "2 main f", "3 main h", "4"], 1) == ["start 1 main", "start 2 f", "end 3 f", "start 3 h", "end 4 h", "end 4 main"]
    assert steady_events(["1 f", "2 f f", "3 f f"], 2) == ["start 2 f", "start 3 f"]
    assert steady_events(["1 a", "2 b", "3 a"], 2) == []
    assert steady_events([], 3) == []

if __name__ == "__main__":
    tests()
    print("ok")
