#include <bits/stdc++.h>
#include "check.h"
using namespace std;

bool canFinish(long long n, const vector<vector<long long>>& deps) {
    vector<vector<int>> dependents(n);
    vector<int> waiting(n, 0), ready;
    for (auto& d : deps) {
        dependents[d[1]].push_back(d[0]);
        ++waiting[d[0]];
    }
    for (int i = 0; i < n; ++i)
        if (waiting[i] == 0) ready.push_back(i);
    for (size_t i = 0; i < ready.size(); ++i)          // index, because ready grows
        for (int t : dependents[ready[i]])
            if (--waiting[t] == 0) ready.push_back(t);
    return (long long)ready.size() == n;
}

int main() {
    CHECK((canFinish(2, vector<vector<long long>>{{1, 0}}) == true));
    CHECK((canFinish(2, vector<vector<long long>>{{1, 0}, {0, 1}}) == false));
    CHECK((canFinish(3, vector<vector<long long>>{}) == true));
    CHECK((canFinish(4, vector<vector<long long>>{{1, 0}, {2, 1}, {3, 2}, {1, 3}}) == false));
    CHECK((canFinish(0, vector<vector<long long>>{}) == true));
    puts("ok");
}
