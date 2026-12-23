#include <bits/stdc++.h>
#include "check.h"
using namespace std;

//@solution
long long cheapest(int n, const vector<array<int, 3>>& roads, int src, int dst, int coupons) {
    vector<vector<pair<int, int>>> adj(n);
    for (auto [a, b, cost] : roads) {
        adj[a].push_back({b, cost});
        adj[b].push_back({a, cost});
    }
    const long long INF = LLONG_MAX;
    vector<vector<long long>> dist(n, vector<long long>(coupons + 1, INF));  // (city, used)
    using Item = tuple<long long, int, int>;
    priority_queue<Item, vector<Item>, greater<>> heap;
    auto relax = [&](long long d, int v, int used) {
        if (d < dist[v][used]) {
            dist[v][used] = d;
            heap.push({d, v, used});
        }
    };
    relax(0, src, 0);
    while (!heap.empty()) {
        auto [d, u, used] = heap.top();
        heap.pop();
        if (u == dst) return d;
        if (d > dist[u][used]) continue;         // stale entry
        for (auto [v, cost] : adj[u]) {
            relax(d + cost, v, used);
            if (used < coupons) relax(d + cost / 2, v, used + 1);
        }
    }
    return -1;
}
//@stub
long long cheapest(int n, const vector<array<int, 3>>& roads, int src, int dst, int coupons) { throw logic_error("todo"); }
//@end

int main() {
    vector<array<int, 3>> roads{{0, 1, 4}, {2, 1, 3}, {1, 4, 11}, {3, 2, 3}, {3, 4, 2}};
    CHECK(cheapest(5, roads, 0, 4, 0) == 12);
    CHECK(cheapest(5, roads, 0, 4, 1) == 9);
    CHECK(cheapest(5, roads, 0, 4, 9) == 5);
    CHECK(cheapest(3, {{0, 1, 5}}, 0, 2, 1) == -1);
    CHECK(cheapest(1, {}, 0, 0, 0) == 0);
    puts("ok");
}
