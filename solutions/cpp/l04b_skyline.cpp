#include <bits/stdc++.h>
#include "check.h"
using namespace std;

vector<vector<long long>> skyline(const vector<vector<long long>>& buildings) {
    auto todo = buildings;
    sort(todo.begin(), todo.end());
    set<long long> edges;
    for (auto& b : buildings) edges.insert({b[0], b[1]});
    vector<vector<long long>> out;
    priority_queue<pair<long long, long long>> heap;   // height, right edge
    size_t i = 0;
    for (long long x : edges) {
        for (; i < todo.size() && todo[i][0] <= x; ++i) heap.push({todo[i][2], todo[i][1]});
        while (!heap.empty() && heap.top().second <= x) heap.pop();
        long long height = heap.empty() ? 0 : heap.top().first;
        if (out.empty() || out.back()[1] != height) out.push_back({x, height});
    }
    return out;
}

int main() {
    CHECK((skyline(vector<vector<long long>>{{2, 9, 10}, {3, 7, 15}, {5, 12, 12}}) == vector<vector<long long>>{{2, 10}, {3, 15}, {7, 12}, {12, 0}}));
    CHECK((skyline(vector<vector<long long>>{{0, 2, 3}, {2, 5, 3}}) == vector<vector<long long>>{{0, 3}, {5, 0}}));
    CHECK((skyline(vector<vector<long long>>{{1, 3, 4}, {5, 6, 1}}) == vector<vector<long long>>{{1, 4}, {3, 0}, {5, 1}, {6, 0}}));
    CHECK((skyline(vector<vector<long long>>{}) == vector<vector<long long>>{}));
    CHECK((skyline(vector<vector<long long>>{{1, 5, 2}, {1, 5, 7}}) == vector<vector<long long>>{{1, 7}, {5, 0}}));
    puts("ok");
}
