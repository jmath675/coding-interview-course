#include <bits/stdc++.h>
#include "check.h"
using namespace std;

int maxProfit(vector<array<int, 3>> jobs) { throw logic_error("todo"); }

int main() {
    CHECK(maxProfit({{1, 3, 50}, {2, 4, 10}, {3, 5, 40}, {3, 6, 70}}) == 120);
    CHECK(maxProfit({{1, 2, 20}, {1, 3, 20}, {1, 4, 100}, {2, 5, 70}, {3, 5, 60}}) == 100);
    CHECK(maxProfit({{1, 2, 5}, {1, 3, 6}, {1, 4, 4}}) == 6);
    CHECK(maxProfit({}) == 0);
    puts("ok");
}
