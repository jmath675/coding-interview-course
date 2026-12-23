class ListsIterator:
    def __init__(self, lists: list[list[int]]):
        raise NotImplementedError
    def next(self) -> int | None:
        raise NotImplementedError
    def state(self) -> tuple[int, int]:
        raise NotImplementedError
    def restore(self, state: tuple[int, int]) -> None:
        raise NotImplementedError

def tests():
    data = [[], [1, 2], [], [], [3], []]
    full = [1, 2, 3, None, None]
    # resume from every possible point and compare with an uninterrupted run
    for stop in range(len(full) + 1):
        it = ListsIterator(data)
        head = [it.next() for _ in range(stop)]
        saved = it.state()
        it.next()                              # moving on must not change the saved state
        fresh = ListsIterator(data)
        fresh.restore(saved)
        assert head + [fresh.next() for _ in range(len(full) - stop)] == full
    assert ListsIterator([]).next() is None

if __name__ == "__main__":
    tests()
    print("ok")
