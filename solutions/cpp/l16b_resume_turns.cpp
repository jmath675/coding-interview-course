#include <bits/stdc++.h>
#include "check.h"
using namespace std;

vector<long long> resumeTurns(const vector<vector<long long>>& lists, long long skip, long long take) {
    auto readAfter = [&](long long rounds) {
        long long total = 0;
        for (auto& l : lists) total += min(rounds, (long long)l.size());
        return total;
    };
    long long longest = 0;
    for (auto& l : lists) longest = max(longest, (long long)l.size());
    long long lo = 0, hi = longest;
    while (lo < hi) {                              // last round that starts at or before skip
        long long mid = lo + (hi - lo + 1) / 2;
        if (readAfter(mid) <= skip) lo = mid;
        else hi = mid - 1;
    }
    long long left = skip - readAfter(lo);
    vector<long long> out;
    for (long long i = lo; i < longest; ++i)
        for (auto& l : lists) {
            if ((long long)out.size() == take) return out;
            if (i >= (long long)l.size()) continue;
            if (left > 0) --left;
            else out.push_back(l[i]);
        }
    return out;
}

int main() {
    CHECK((resumeTurns(vector<vector<long long>>{{1, 2, 3}, {4}, {5, 6}}, 2, 3) == vector<long long>{5, 2, 6}));
    CHECK((resumeTurns(vector<vector<long long>>{{1, 2, 3}, {4}, {5, 6}}, 0, 99) == vector<long long>{1, 4, 5, 2, 6, 3}));
    CHECK((resumeTurns(vector<vector<long long>>{{1, 2, 3}, {4}, {5, 6}}, 6, 2) == vector<long long>{}));
    CHECK((resumeTurns(vector<vector<long long>>{}, 0, 5) == vector<long long>{}));
    CHECK((resumeTurns(vector<vector<long long>>{{1, 2, 3, 4}, {}}, 3, 1) == vector<long long>{4}));
    puts("ok");
}
