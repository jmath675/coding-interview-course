#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long buildTime(const vector<long long>& times, const vector<vector<long long>>& deps) {
    size_t n = times.size(), done = 0;
    vector<vector<int>> dependents(n);
    vector<int> waiting(n, 0), ready;
    vector<long long> start(n, 0);
    for (auto& d : deps) {
        dependents[d[1]].push_back(d[0]);
        ++waiting[d[0]];
    }
    for (size_t i = 0; i < n; ++i)
        if (waiting[i] == 0) ready.push_back(i);
    long long finish = 0;
    while (!ready.empty()) {
        int task = ready.back();
        ready.pop_back();
        ++done;
        long long end = start[task] + times[task];
        finish = max(finish, end);
        for (int t : dependents[task]) {
            start[t] = max(start[t], end);
            if (--waiting[t] == 0) ready.push_back(t);
        }
    }
    return done == n ? finish : -1;
}

int main() {
    CHECK((buildTime(vector<long long>{3, 2, 4}, vector<vector<long long>>{{2, 0}, {2, 1}}) == 7));
    CHECK((buildTime(vector<long long>{5, 1, 1}, vector<vector<long long>>{{1, 0}, {2, 1}}) == 7));
    CHECK((buildTime(vector<long long>{1, 1}, vector<vector<long long>>{{0, 1}, {1, 0}}) == -1));
    CHECK((buildTime(vector<long long>{4, 9}, vector<vector<long long>>{}) == 9));
    CHECK((buildTime(vector<long long>{}, vector<vector<long long>>{}) == 0));
    puts("ok");
}
