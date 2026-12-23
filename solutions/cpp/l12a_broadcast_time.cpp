#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long broadcastTime(long long n, const vector<vector<long long>>& links, long long src) {
    vector<vector<pair<int, long long>>> adj(n);
    for (auto& l : links) adj[l[0]].push_back({(int)l[1], l[2]});
    vector<char> heard(n, 0);
    using Item = pair<long long, int>;
    priority_queue<Item, vector<Item>, greater<>> heap;
    heap.push({0, (int)src});
    long long count = 0, last = 0;
    while (!heap.empty()) {
        auto [t, u] = heap.top();
        heap.pop();
        if (heard[u]) continue;
        heard[u] = 1;
        ++count;
        last = t;                                  // times leave the heap in order
        for (auto [v, ms] : adj[u])
            if (!heard[v]) heap.push({t + ms, v});
    }
    return count == n ? last : -1;
}

int main() {
    CHECK((broadcastTime(4, vector<vector<long long>>{{1, 0, 1}, {1, 2, 1}, {2, 3, 1}}, 1) == 2));
    CHECK((broadcastTime(2, vector<vector<long long>>{{0, 1, 5}}, 1) == -1));
    CHECK((broadcastTime(3, vector<vector<long long>>{{0, 1, 10}, {0, 2, 1}, {2, 1, 2}}, 0) == 3));
    CHECK((broadcastTime(1, vector<vector<long long>>{}, 0) == 0));
    CHECK((broadcastTime(2, vector<vector<long long>>{{0, 1, 5}, {0, 1, 3}}, 0) == 3));
    puts("ok");
}
