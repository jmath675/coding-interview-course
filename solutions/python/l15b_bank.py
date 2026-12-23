from collections import deque

def bank(commands: list[str]) -> list[str]:
    balance: dict[str, int] = {}
    sent: dict[str, int] = {}
    pending: deque[tuple[int, str, int]] = deque()

    def withdraw(name: str, amount: int) -> bool:
        if balance.get(name, -1) < amount:
            return False
        balance[name] -= amount
        sent[name] += amount
        return True

    def run(now: int, op: str, args: list[str]) -> str:
        if op == "TOP":
            ranked = sorted(sent.items(), key=lambda kv: (-kv[1], kv[0]))
            return ",".join(f"{name}({total})" for name, total in ranked[:int(args[0])])
        name, amount = args[0], int(args[-1])
        if op == "DEPOSIT":
            balance[name] = balance.get(name, 0) + amount
            sent.setdefault(name, 0)
        elif op == "PAY":
            if not withdraw(name, amount):
                return "fail"
            pending.append((now + 100, name, amount * 2 // 100))
        else:
            to = args[1]
            if to == name or to not in balance or not withdraw(name, amount):
                return "fail"
            balance[to] += amount
        return str(balance[name])

    out = []
    for line in commands:
        time, op, *args = line.split()
        while pending and pending[0][0] <= int(time):
            _, name, amount = pending.popleft()
            balance[name] += amount
        out.append(run(int(time), op, args))
    return out

def tests():
    assert bank(["1 DEPOSIT a 1000", "2 PAY a 500", "101 DEPOSIT a 0", "102 DEPOSIT a 0"]) == ["1000", "500", "500", "510"]
    assert bank(["1 DEPOSIT a 100", "2 DEPOSIT b 50", "3 MOVE a b 30", "4 PAY b 80", "5 TOP 5"]) == ["100", "50", "70", "0", "b(80),a(30)"]
    assert bank(["1 PAY x 5", "2 DEPOSIT a 10", "3 PAY a 11", "4 MOVE a a 1", "5 MOVE a z 1", "6 TOP 1"]) == ["fail", "10", "fail", "fail", "fail", "a(0)"]
    assert bank(["1 DEPOSIT b 9", "1 DEPOSIT a 9", "2 TOP 2"]) == ["9", "9", "a(0),b(0)"]
    assert bank([]) == []

if __name__ == "__main__":
    tests()
    print("ok")
