def ledger(commands: list[str]) -> list[str]:
    balance: dict[str, int] = {}
    out = []
    for line in commands:
        op, name, *rest = line.split()
        if op == "OPEN":
            out.append("exists" if name in balance else "ok")
            balance.setdefault(name, 0)
        elif name not in balance:
            out.append("missing")
        else:
            if op == "DEPOSIT":
                balance[name] += int(rest[0])
            out.append(str(balance[name]))
    return out

def tests():
    assert ledger(["OPEN a", "DEPOSIT a 50", "DEPOSIT a 25", "BALANCE a"]) == ["ok", "50", "75", "75"]
    assert ledger(["BALANCE a", "OPEN a", "OPEN a"]) == ["missing", "ok", "exists"]
    assert ledger(["DEPOSIT z 5"]) == ["missing"]
    assert ledger([]) == []
    assert ledger(["OPEN a", "OPEN b", "DEPOSIT b 7", "BALANCE a"]) == ["ok", "ok", "7", "0"]

if __name__ == "__main__":
    tests()
    print("ok")
