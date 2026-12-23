#@solution
class ListsIterator:
    def __init__(self, lists: list[list[int]]):
        self.lists = lists
        self.i = self.j = 0                    # the next item to look at

    def next(self) -> int | None:
        while self.i < len(self.lists) and self.j >= len(self.lists[self.i]):
            self.i, self.j = self.i + 1, 0     # skip finished and empty lists
        if self.i == len(self.lists):
            return None
        value = self.lists[self.i][self.j]
        self.j += 1
        return value

    def state(self) -> tuple[int, int]:
        return (self.i, self.j)

    def restore(self, state: tuple[int, int]) -> None:
        self.i, self.j = state
#@stub
class ListsIterator:
    def __init__(self, lists: list[list[int]]):
        raise NotImplementedError
    def next(self) -> int | None:
        raise NotImplementedError
    def state(self) -> tuple[int, int]:
        raise NotImplementedError
    def restore(self, state: tuple[int, int]) -> None:
        raise NotImplementedError
#@end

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
