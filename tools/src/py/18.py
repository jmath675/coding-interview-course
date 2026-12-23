#@solution
def to_events(samples: list[tuple[int, list[str]]]) -> list[tuple[str, int, str]]:
    events, prev = [], []
    for ts, stack in samples:
        same = 0
        while same < min(len(prev), len(stack)) and prev[same] == stack[same]:
            same += 1                              # frames still running
        for name in reversed(prev[same:]):
            events.append(("end", ts, name))       # innermost ends first
        for name in stack[same:]:
            events.append(("start", ts, name))     # outermost starts first
        prev = stack
    return events
#@stub
def to_events(samples: list[tuple[int, list[str]]]) -> list[tuple[str, int, str]]:
    raise NotImplementedError
#@end

def tests():
    assert to_events([(1, ["main"]), (2, ["main", "f", "g"]), (3, ["main", "h"]), (4, [])]) == [
        ("start", 1, "main"), ("start", 2, "f"), ("start", 2, "g"),
        ("end", 3, "g"), ("end", 3, "f"), ("start", 3, "h"),
        ("end", 4, "h"), ("end", 4, "main")]
    # recursion: the same name at different depths is a different call
    assert to_events([(1, ["f"]), (2, ["f", "f"]), (3, ["f"])]) == [
        ("start", 1, "f"), ("start", 2, "f"), ("end", 3, "f")]
    assert to_events([]) == []
