#@solution
class Node:
    __slots__ = ("key", "val", "prev", "next")
    def __init__(self, key=0, val=0):
        self.key, self.val = key, val
        self.prev = self.next = None

class LRUCache:
    def __init__(self, capacity: int):
        self.cap = capacity
        self.map: dict[int, Node] = {}
        self.head, self.tail = Node(), Node()      # sentinels
        self.head.next, self.tail.prev = self.tail, self.head

    def _unlink(self, n: Node) -> None:
        n.prev.next, n.next.prev = n.next, n.prev

    def _push_front(self, n: Node) -> None:
        n.prev, n.next = self.head, self.head.next
        self.head.next.prev = n
        self.head.next = n

    def get(self, key: int) -> int | None:
        n = self.map.get(key)
        if n is None:
            return None
        self._unlink(n)
        self._push_front(n)
        return n.val

    def put(self, key: int, val: int) -> None:
        if self.cap <= 0:
            return
        if key in self.map:
            n = self.map[key]
            n.val = val
            self._unlink(n)
        else:
            if len(self.map) == self.cap:
                old = self.tail.prev
                self._unlink(old)
                del self.map[old.key]
            n = self.map[key] = Node(key, val)
        self._push_front(n)
#@stub
class LRUCache:
    def __init__(self, capacity: int):
        raise NotImplementedError
    def get(self, key: int) -> int | None:
        raise NotImplementedError
    def put(self, key: int, val: int) -> None:
        raise NotImplementedError
#@end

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
