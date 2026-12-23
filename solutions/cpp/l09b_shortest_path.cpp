#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long shortestPath(const vector<vector<long long>>& grid, long long breaks) {
    int rows = grid.size(), cols = grid[0].size();
    vector<vector<long long>> mostLeft(rows, vector<long long>(cols, -1));
    mostLeft[0][0] = breaks;
    queue<tuple<int, int, long long, int>> q;
    q.push({0, 0, breaks, 0});
    constexpr int D[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    while (!q.empty()) {
        auto [r, c, left, steps] = q.front();
        q.pop();
        if (r == rows - 1 && c == cols - 1) return steps;
        for (auto [dr, dc] : D) {
            int nr = r + dr, nc = c + dc;
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
            long long after = left - grid[nr][nc];
            if (after <= mostLeft[nr][nc]) continue;
            mostLeft[nr][nc] = after;
            q.push({nr, nc, after, steps + 1});
        }
    }
    return -1;
}

int main() {
    CHECK((shortestPath(vector<vector<long long>>{{0, 0, 0}, {1, 1, 0}, {0, 0, 0}, {0, 1, 1}, {0, 0, 0}}, 1) == 6));
    CHECK((shortestPath(vector<vector<long long>>{{0, 1, 1}, {1, 1, 1}, {1, 0, 0}}, 1) == -1));
    CHECK((shortestPath(vector<vector<long long>>{{0}}, 0) == 0));
    CHECK((shortestPath(vector<vector<long long>>{{0, 0, 0}, {1, 1, 0}, {0, 0, 0}, {0, 1, 1}, {0, 0, 0}}, 0) == 10));
    CHECK((shortestPath(vector<vector<long long>>{{0, 1}, {1, 0}}, 1) == 2));
    puts("ok");
}
