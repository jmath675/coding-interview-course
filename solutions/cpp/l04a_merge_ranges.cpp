#include <bits/stdc++.h>
#include "check.h"
using namespace std;

vector<vector<long long>> mergeRanges(const vector<vector<long long>>& ranges) {
    auto sorted = ranges;
    sort(sorted.begin(), sorted.end());
    vector<vector<long long>> out;
    for (auto& r : sorted) {
        if (!out.empty() && r[0] <= out.back()[1]) out.back()[1] = max(out.back()[1], r[1]);
        else out.push_back(r);
    }
    return out;
}

int main() {
    CHECK((mergeRanges(vector<vector<long long>>{{1, 3}, {2, 6}, {8, 10}}) == vector<vector<long long>>{{1, 6}, {8, 10}}));
    CHECK((mergeRanges(vector<vector<long long>>{{4, 5}, {1, 4}}) == vector<vector<long long>>{{1, 5}}));
    CHECK((mergeRanges(vector<vector<long long>>{{1, 9}, {2, 3}}) == vector<vector<long long>>{{1, 9}}));
    CHECK((mergeRanges(vector<vector<long long>>{}) == vector<vector<long long>>{}));
    CHECK((mergeRanges(vector<vector<long long>>{{1, 2}, {3, 4}}) == vector<vector<long long>>{{1, 2}, {3, 4}}));
    puts("ok");
}
