#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long shortestPath(const vector<vector<long long>>& grid, long long breaks) {
    throw logic_error("todo");
}

int main() {
    CHECK((shortestPath(vector<vector<long long>>{{0, 0, 0}, {1, 1, 0}, {0, 0, 0}, {0, 1, 1}, {0, 0, 0}}, 1) == 6));
    CHECK((shortestPath(vector<vector<long long>>{{0, 1, 1}, {1, 1, 1}, {1, 0, 0}}, 1) == -1));
    CHECK((shortestPath(vector<vector<long long>>{{0}}, 0) == 0));
    CHECK((shortestPath(vector<vector<long long>>{{0, 0, 0}, {1, 1, 0}, {0, 0, 0}, {0, 1, 1}, {0, 0, 0}}, 0) == 10));
    CHECK((shortestPath(vector<vector<long long>>{{0, 1}, {1, 0}}, 1) == 2));
    puts("ok");
}
