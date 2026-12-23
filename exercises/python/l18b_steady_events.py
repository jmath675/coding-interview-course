def steady_events(samples: list[str], n: int) -> list[str]:
    raise NotImplementedError

def tests():
    assert steady_events(["1 main", "2 main f", "3 main f g", "4 main"], 2) == ["start 2 main", "start 3 f", "end 4 f"]
    assert steady_events(["1 main", "2 main f", "3 main h", "4"], 1) == ["start 1 main", "start 2 f", "end 3 f", "start 3 h", "end 4 h", "end 4 main"]
    assert steady_events(["1 f", "2 f f", "3 f f"], 2) == ["start 2 f", "start 3 f"]
    assert steady_events(["1 a", "2 b", "3 a"], 2) == []
    assert steady_events([], 3) == []

if __name__ == "__main__":
    tests()
    print("ok")
