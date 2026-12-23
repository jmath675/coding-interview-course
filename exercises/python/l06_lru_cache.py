class LRUCache:
    def __init__(self, capacity: int):
        raise NotImplementedError
    def get(self, key: int) -> int | None:
        raise NotImplementedError
    def put(self, key: int, val: int) -> None:
        raise NotImplementedError

def tests():
    c = LRUCache(2)
    c.put(1, 1); c.put(2, 2)
    assert c.get(1) == 1
    c.put(3, 3)
    assert c.get(2) is None
    c.put(1, 10); c.put(4, 4)
    assert c.get(3) is None
    assert c.get(1) == 10 and c.get(4) == 4
    one = LRUCache(1)
    one.put(1, 1); one.put(2, 2)
    assert one.get(1) is None and one.get(2) == 2

if __name__ == "__main__":
    tests()
    print("ok")
