#include <bits/stdc++.h>
#include "check.h"
using namespace std;

//@solution
int spreadTime(vector<vector<int>> grid) {
    int rows = grid.size(), cols = grid[0].size(), healthy = 0, minutes = 0;
    queue<array<int, 3>> q;                      // row, col, minute
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c) {
            if (grid[r][c] == 2) q.push({r, c, 0});   // every source starts at minute 0
            else if (grid[r][c] == 1) ++healthy;
        }
    constexpr int D[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    while (!q.empty()) {
        auto [r, c, t] = q.front();
        q.pop();
        minutes = t;
        for (auto [dr, dc] : D) {
            int nr = r + dr, nc = c + dc;
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols || grid[nr][nc] != 1) continue;
            grid[nr][nc] = 2;                    // mark when pushed, not when popped
            --healthy;
            q.push({nr, nc, t + 1});
        }
    }
    return healthy == 0 ? minutes : -1;
}
//@stub
int spreadTime(vector<vector<int>> grid) { throw logic_error("todo"); }
//@end

int main() {
    CHECK(spreadTime({{2, 1, 1}, {1, 1, 0}, {0, 1, 1}}) == 4);
    CHECK(spreadTime({{2, 1, 1}, {0, 1, 1}, {1, 0, 1}}) == -1);
    CHECK(spreadTime({{0, 2}}) == 0);
    CHECK(spreadTime({{2, 1, 1, 1, 2}}) == 2);
    CHECK(spreadTime(vector<vector<int>>{vector<int>{1}}) == -1);
    puts("ok");
}
