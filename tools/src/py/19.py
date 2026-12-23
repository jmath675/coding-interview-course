#@solution
from collections import deque

class RateLimiter:
    """Allow at most `limit` requests per client in any `window` seconds."""

    def __init__(self, limit: int, window: int):
        self.limit, self.window = limit, window
        self.hits: dict[str, deque[int]] = {}

    def allow(self, client: str, now: int) -> bool:
        q = self.hits.setdefault(client, deque())
        while q and q[0] <= now - self.window:
            q.popleft()
        if len(q) >= self.limit:
            return False
        q.append(now)
        return True

    def sweep(self, now: int) -> None:
        """Forget idle clients. Call this periodically."""
        for client in [c for c, q in self.hits.items() if not q or q[-1] <= now - self.window]:
            del self.hits[client]
#@stub
class RateLimiter:
    """Allow at most `limit` requests per client in any `window` seconds."""

    def __init__(self, limit: int, window: int, hits={}):
        self.limit = limit
        self.window = window
        self.hits = hits

    def allow(self, client: str, now: int) -> bool:
        q = self.hits.setdefault(client, [])
        q.append(now)
        while q[0] < now - self.window:
            q.pop(0)
        return len(q) <= self.limit
#@end

def tests():
    r = RateLimiter(2, 10)
    assert [r.allow("a", t) for t in (0, 1, 2)] == [True, True, False]
    assert r.allow("b", 2) is True, "clients are independent"
    assert r.allow("a", 10) is True, "the hit at 0 is exactly one window old, so it has expired"
    r2 = RateLimiter(2, 10)
    assert r2.allow("a", 10) is True, "two limiters must not share state"
    r3 = RateLimiter(1, 10)
    assert r3.allow("a", 0) is True
    assert r3.allow("a", 5) is False
    assert r3.allow("a", 11) is True, "a rejected request must not use up quota"
