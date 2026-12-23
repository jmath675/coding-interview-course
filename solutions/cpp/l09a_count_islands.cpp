#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long countIslands(const vector<vector<long long>>& grid) {
    auto land = grid;
    int rows = grid.size(), cols = grid[0].size();
    function<void(int, int)> sink = [&](int r, int c) {
        if (r < 0 || r >= rows || c < 0 || c >= cols || land[r][c] == 0) return;
        land[r][c] = 0;
        sink(r + 1, c); sink(r - 1, c); sink(r, c + 1); sink(r, c - 1);
    };
    long long islands = 0;
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c)
            if (land[r][c]) {
                ++islands;
                sink(r, c);
            }
    return islands;
}

int main() {
    CHECK((countIslands(vector<vector<long long>>{{1, 1, 0}, {0, 0, 0}, {0, 1, 1}}) == 2));
    CHECK((countIslands(vector<vector<long long>>{{1, 0}, {0, 1}}) == 2));
    CHECK((countIslands(vector<vector<long long>>{{0, 0}}) == 0));
    CHECK((countIslands(vector<vector<long long>>{{1}}) == 1));
    CHECK((countIslands(vector<vector<long long>>{{1, 1, 1}, {1, 0, 1}, {1, 1, 1}}) == 1));
    puts("ok");
}
