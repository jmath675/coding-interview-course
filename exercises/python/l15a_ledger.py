def ledger(commands: list[str]) -> list[str]:
    raise NotImplementedError

def tests():
    assert ledger(["OPEN a", "DEPOSIT a 50", "DEPOSIT a 25", "BALANCE a"]) == ["ok", "50", "75", "75"]
    assert ledger(["BALANCE a", "OPEN a", "OPEN a"]) == ["missing", "ok", "exists"]
    assert ledger(["DEPOSIT z 5"]) == ["missing"]
    assert ledger([]) == []
    assert ledger(["OPEN a", "OPEN b", "DEPOSIT b 7", "BALANCE a"]) == ["ok", "ok", "7", "0"]

if __name__ == "__main__":
    tests()
    print("ok")
