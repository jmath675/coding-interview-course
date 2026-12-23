#include <bits/stdc++.h>
#include "check.h"
using namespace std;

optional<vector<int>> buildOrder(int n, const vector<pair<int, int>>& deps) { throw logic_error("todo"); }

int main() {
    using V = vector<int>;
    CHECK((buildOrder(4, {{1, 0}, {2, 0}, {3, 1}, {3, 2}}) == V{0, 1, 2, 3}));
    CHECK((buildOrder(3, {{0, 2}}) == V{1, 2, 0}));
    CHECK(!buildOrder(2, {{0, 1}, {1, 0}}));
    CHECK(!buildOrder(1, {{0, 0}}));
    CHECK(buildOrder(0, {}) == V{});
    puts("ok");
}
