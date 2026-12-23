#@solution
from bisect import bisect_right

def max_profit(jobs: list[tuple[int, int, int]]) -> int:
    jobs = sorted(jobs, key=lambda j: j[1])        # by end time
    ends = [end for _, end, _ in jobs]
    dp = [0] * (len(jobs) + 1)                     # dp[i]: best using the first i jobs
    for i, (start, _, profit) in enumerate(jobs):
        j = bisect_right(ends, start, 0, i)        # jobs that finish by our start
        dp[i + 1] = max(dp[i], dp[j] + profit)     # skip it, or take it
    return dp[-1]
#@stub
def max_profit(jobs: list[tuple[int, int, int]]) -> int:
    raise NotImplementedError
#@end

def tests():
    assert max_profit([(1, 3, 50), (2, 4, 10), (3, 5, 40), (3, 6, 70)]) == 120
    assert max_profit([(1, 2, 20), (1, 3, 20), (1, 4, 100), (2, 5, 70), (3, 5, 60)]) == 100
    assert max_profit([(1, 2, 5), (1, 3, 6), (1, 4, 4)]) == 6
    assert max_profit([]) == 0
