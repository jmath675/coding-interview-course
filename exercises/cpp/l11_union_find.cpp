#include <bits/stdc++.h>
#include "check.h"
using namespace std;

int fullyConnectedAt(int n, vector<array<int, 3>> logs) { throw logic_error("todo"); }

int main() {
    vector<array<int, 3>> logs{{9, 2, 3}, {1, 0, 1}, {4, 0, 1}, {6, 1, 2}, {12, 0, 3}};
    CHECK(fullyConnectedAt(4, logs) == 9);
    CHECK(fullyConnectedAt(5, logs) == -1);
    CHECK(fullyConnectedAt(1, {}) == 0);
    puts("ok");
}
