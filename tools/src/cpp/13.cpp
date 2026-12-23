#include <bits/stdc++.h>
#include "check.h"
using namespace std;

//@solution
int maxProfit(vector<array<int, 3>> jobs) {      // start, end, profit
    sort(jobs.begin(), jobs.end(), [](auto& a, auto& b) { return a[1] < b[1]; });
    vector<int> ends;
    for (auto& job : jobs) ends.push_back(job[1]);
    vector<int> dp(jobs.size() + 1, 0);          // dp[i]: best using the first i jobs
    for (size_t i = 0; i < jobs.size(); ++i) {
        auto [start, end, profit] = jobs[i];
        size_t j = upper_bound(ends.begin(), ends.begin() + i, start) - ends.begin();
        dp[i + 1] = max(dp[i], dp[j] + profit);  // skip it, or take it
    }
    return dp.back();
}
//@stub
int maxProfit(vector<array<int, 3>> jobs) { throw logic_error("todo"); }
//@end

int main() {
    CHECK(maxProfit({{1, 3, 50}, {2, 4, 10}, {3, 5, 40}, {3, 6, 70}}) == 120);
    CHECK(maxProfit({{1, 2, 20}, {1, 3, 20}, {1, 4, 100}, {2, 5, 70}, {3, 5, 60}}) == 100);
    CHECK(maxProfit({{1, 2, 5}, {1, 3, 6}, {1, 4, 4}}) == 6);
    CHECK(maxProfit({}) == 0);
    puts("ok");
}
