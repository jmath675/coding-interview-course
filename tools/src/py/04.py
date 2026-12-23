#@solution
def min_rooms(meetings: list[tuple[int, int]]) -> int:
    events = []
    for start, end in meetings:
        events.append((start, 1))
        events.append((end, -1))
    events.sort()                  # at equal times -1 sorts first: end frees the room
    rooms = best = 0
    for _, delta in events:
        rooms += delta
        best = max(best, rooms)
    return best
#@stub
def min_rooms(meetings: list[tuple[int, int]]) -> int:
    raise NotImplementedError
#@end

def tests():
    assert min_rooms([(0, 30), (5, 10), (15, 20)]) == 2
    assert min_rooms([(7, 10), (2, 4)]) == 1
    assert min_rooms([(1, 5), (5, 9)]) == 1
    assert min_rooms([(1, 4), (2, 5), (3, 6)]) == 3
    assert min_rooms([]) == 0
