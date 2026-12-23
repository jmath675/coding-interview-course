#include <bits/stdc++.h>
#include "check.h"
using namespace std;

//@solution
struct DSU {
    vector<int> parent, size;
    int groups;
    explicit DSU(int n) : parent(n), size(n, 1), groups(n) {
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int x) {
        while (parent[x] != x) x = parent[x] = parent[parent[x]];  // path halving
        return x;
    }
    bool unite(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return false;
        if (size[a] < size[b]) swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        --groups;
        return true;
    }
};

int fullyConnectedAt(int n, vector<array<int, 3>> logs) {
    if (n <= 1) return 0;
    sort(logs.begin(), logs.end());              // arrays compare by time first
    DSU dsu(n);
    for (auto [t, a, b] : logs)
        if (dsu.unite(a, b) && dsu.groups == 1) return t;
    return -1;
}
//@stub
int fullyConnectedAt(int n, vector<array<int, 3>> logs) { throw logic_error("todo"); }
//@end

int main() {
    vector<array<int, 3>> logs{{9, 2, 3}, {1, 0, 1}, {4, 0, 1}, {6, 1, 2}, {12, 0, 3}};
    CHECK(fullyConnectedAt(4, logs) == 9);
    CHECK(fullyConnectedAt(5, logs) == -1);
    CHECK(fullyConnectedAt(1, {}) == 0);
    puts("ok");
}
