def bank(commands: list[str]) -> list[str]:
    raise NotImplementedError

def tests():
    assert bank(["1 DEPOSIT a 1000", "2 PAY a 500", "101 DEPOSIT a 0", "102 DEPOSIT a 0"]) == ["1000", "500", "500", "510"]
    assert bank(["1 DEPOSIT a 100", "2 DEPOSIT b 50", "3 MOVE a b 30", "4 PAY b 80", "5 TOP 5"]) == ["100", "50", "70", "0", "b(80),a(30)"]
    assert bank(["1 PAY x 5", "2 DEPOSIT a 10", "3 PAY a 11", "4 MOVE a a 1", "5 MOVE a z 1", "6 TOP 1"]) == ["fail", "10", "fail", "fail", "fail", "a(0)"]
    assert bank(["1 DEPOSIT b 9", "1 DEPOSIT a 9", "2 TOP 2"]) == ["9", "9", "a(0),b(0)"]
    assert bank([]) == []

if __name__ == "__main__":
    tests()
    print("ok")
