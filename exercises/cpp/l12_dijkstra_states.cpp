#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long cheapest(int n, const vector<array<int, 3>>& roads, int src, int dst, int coupons) { throw logic_error("todo"); }

int main() {
    vector<array<int, 3>> roads{{0, 1, 4}, {2, 1, 3}, {1, 4, 11}, {3, 2, 3}, {3, 4, 2}};
    CHECK(cheapest(5, roads, 0, 4, 0) == 12);
    CHECK(cheapest(5, roads, 0, 4, 1) == 9);
    CHECK(cheapest(5, roads, 0, 4, 9) == 5);
    CHECK(cheapest(3, {{0, 1, 5}}, 0, 2, 1) == -1);
    CHECK(cheapest(1, {}, 0, 0, 0) == 0);
    puts("ok");
}
