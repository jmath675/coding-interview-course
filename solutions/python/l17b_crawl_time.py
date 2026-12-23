import heapq
from collections import deque

def crawl_time(links: list[list[int]], ms: list[int], workers: int) -> int:
    found, seen = deque([0]), {0}
    running: list[tuple[int, int]] = []
    now = 0
    while found or running:
        while found and len(running) < workers:
            page = found.popleft()
            heapq.heappush(running, (now + ms[page], page))
        now = running[0][0]
        while running and running[0][0] == now:
            _, page = heapq.heappop(running)
            for link in links[page]:
                if link not in seen:
                    seen.add(link)
                    found.append(link)
    return now

def tests():
    assert crawl_time([[1, 2], [], []], [10, 20, 30], 2) == 40
    assert crawl_time([[1, 2], [], []], [10, 20, 30], 1) == 60
    assert crawl_time([[]], [7], 3) == 7
    assert crawl_time([[1, 2, 3], [4], [], [], []], [1, 5, 5, 1, 5], 2) == 11
    assert crawl_time([[1], [0]], [2, 3], 4) == 5

if __name__ == "__main__":
    tests()
    print("ok")
