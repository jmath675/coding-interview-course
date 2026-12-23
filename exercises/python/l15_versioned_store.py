class Store:
    def __init__(self):
        raise NotImplementedError
    def set(self, ts: int, key: str, field: str, value: str, ttl: int | None = None) -> None:
        raise NotImplementedError
    def delete(self, ts: int, key: str, field: str) -> bool:
        raise NotImplementedError
    def get(self, key: str, field: str, at: int) -> str | None:
        raise NotImplementedError
    def scan(self, key: str, prefix: str, at: int) -> list[str]:
        raise NotImplementedError

def tests():
    s = Store()
    # level 1
    s.set(1, "u1", "name", "ada")
    assert s.get("u1", "name", 1) == "ada"
    assert s.get("u1", "nope", 1) is None and s.get("nope", "name", 1) is None
    # level 2
    s.set(2, "u1", "nick", "al"); s.set(3, "u1", "age", "36")
    assert s.scan("u1", "n", 3) == ["name=ada", "nick=al"]
    assert s.scan("u1", "", 3) == ["age=36", "name=ada", "nick=al"]
    # level 3
    s.set(10, "u1", "token", "x", ttl=5)
    assert s.get("u1", "token", 14) == "x" and s.get("u1", "token", 15) is None
    assert s.delete(16, "u1", "token") is False
    assert s.delete(20, "u1", "name") is True
    assert s.scan("u1", "n", 21) == ["nick=al"]
    # level 4
    s.set(30, "u1", "name", "grace")
    assert s.get("u1", "name", 19) == "ada"
    assert s.get("u1", "name", 25) is None
    assert s.get("u1", "name", 30) == "grace"
    assert s.get("u1", "name", 0) is None

if __name__ == "__main__":
    tests()
    print("ok")
