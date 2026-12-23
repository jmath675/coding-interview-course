#include <bits/stdc++.h>
#include "check.h"
using namespace std;

//@solution
optional<vector<int>> buildOrder(int n, const vector<pair<int, int>>& deps) {
    vector<vector<int>> dependents(n);
    vector<int> waiting(n, 0), order;
    for (auto [task, needs] : deps) {
        dependents[needs].push_back(task);
        ++waiting[task];
    }
    priority_queue<int, vector<int>, greater<>> ready;
    for (int i = 0; i < n; ++i)
        if (waiting[i] == 0) ready.push(i);
    while (!ready.empty()) {
        int node = ready.top();
        ready.pop();
        order.push_back(node);
        for (int t : dependents[node])
            if (--waiting[t] == 0) ready.push(t);
    }
    if ((int)order.size() != n) return nullopt;  // leftovers mean a cycle
    return order;
}
//@stub
optional<vector<int>> buildOrder(int n, const vector<pair<int, int>>& deps) { throw logic_error("todo"); }
//@end

int main() {
    using V = vector<int>;
    CHECK((buildOrder(4, {{1, 0}, {2, 0}, {3, 1}, {3, 2}}) == V{0, 1, 2, 3}));
    CHECK((buildOrder(3, {{0, 2}}) == V{1, 2, 0}));
    CHECK(!buildOrder(2, {{0, 1}, {1, 0}}));
    CHECK(!buildOrder(1, {{0, 0}}));
    CHECK(buildOrder(0, {}) == V{});
    puts("ok");
}
