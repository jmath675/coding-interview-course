#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long minCapacity(const vector<int>& weights, int days) { throw logic_error("todo"); }

int main() {
    CHECK(minCapacity({1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 5) == 15);
    CHECK(minCapacity({3, 2, 2, 4, 1, 4}, 3) == 6);
    CHECK(minCapacity({1, 2, 3, 1, 1}, 4) == 3);
    CHECK(minCapacity({7}, 1) == 7);
    puts("ok");
}
