def to_events(samples: list[tuple[int, list[str]]]) -> list[tuple[str, int, str]]:
    raise NotImplementedError

def tests():
    assert to_events([(1, ["main"]), (2, ["main", "f", "g"]), (3, ["main", "h"]), (4, [])]) == [
        ("start", 1, "main"), ("start", 2, "f"), ("start", 2, "g"),
        ("end", 3, "g"), ("end", 3, "f"), ("start", 3, "h"),
        ("end", 4, "h"), ("end", 4, "main")]
    # recursion: the same name at different depths is a different call
    assert to_events([(1, ["f"]), (2, ["f", "f"]), (3, ["f"])]) == [
        ("start", 1, "f"), ("start", 2, "f"), ("end", 3, "f")]
    assert to_events([]) == []

if __name__ == "__main__":
    tests()
    print("ok")
