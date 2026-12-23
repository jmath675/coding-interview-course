#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long countRoutes(const vector<vector<long long>>& grid) {
    vector<long long> routes(grid[0].size(), 0);
    routes[0] = 1;
    for (auto& row : grid)
        for (size_t c = 0; c < row.size(); ++c) {
            if (row[c]) routes[c] = 0;
            else if (c > 0) routes[c] += routes[c - 1];
        }
    return routes.back();
}

int main() {
    CHECK((countRoutes(vector<vector<long long>>{{0, 0, 0}, {0, 1, 0}, {0, 0, 0}}) == 2));
    CHECK((countRoutes(vector<vector<long long>>{{0, 0}, {0, 0}}) == 2));
    CHECK((countRoutes(vector<vector<long long>>{{1}}) == 0));
    CHECK((countRoutes(vector<vector<long long>>{{0}}) == 1));
    CHECK((countRoutes(vector<vector<long long>>{{0, 1}, {1, 0}}) == 0));
    puts("ok");
}
