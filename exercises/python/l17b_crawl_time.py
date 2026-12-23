def crawl_time(links: list[list[int]], ms: list[int], workers: int) -> int:
    raise NotImplementedError

def tests():
    assert crawl_time([[1, 2], [], []], [10, 20, 30], 2) == 40
    assert crawl_time([[1, 2], [], []], [10, 20, 30], 1) == 60
    assert crawl_time([[]], [7], 3) == 7
    assert crawl_time([[1, 2, 3], [4], [], [], []], [1, 5, 5, 1, 5], 2) == 11
    assert crawl_time([[1], [0]], [2, 3], 4) == 5

if __name__ == "__main__":
    tests()
    print("ok")
