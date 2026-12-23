#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long lowestPass(const vector<vector<long long>>& heights) {
    int rows = heights.size(), cols = heights[0].size();
    vector<vector<char>> seen(rows, vector<char>(cols, 0));
    using Item = tuple<long long, int, int>;
    priority_queue<Item, vector<Item>, greater<>> heap;
    heap.push({heights[0][0], 0, 0});
    seen[0][0] = 1;
    constexpr int D[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    while (true) {
        auto [high, r, c] = heap.top();
        heap.pop();
        if (r == rows - 1 && c == cols - 1) return high;
        for (auto [dr, dc] : D) {
            int nr = r + dr, nc = c + dc;
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols || seen[nr][nc]) continue;
            seen[nr][nc] = 1;
            heap.push({max(high, heights[nr][nc]), nr, nc});
        }
    }
}

int main() {
    CHECK((lowestPass(vector<vector<long long>>{{0, 2}, {1, 3}}) == 3));
    CHECK((lowestPass(vector<vector<long long>>{{1, 9, 1}, {1, 9, 1}, {1, 1, 1}}) == 1));
    CHECK((lowestPass(vector<vector<long long>>{{5}}) == 5));
    CHECK((lowestPass(vector<vector<long long>>{{1, 8, 2}, {7, 9, 2}, {3, 3, 1}}) == 7));
    CHECK((lowestPass(vector<vector<long long>>{{3, 1}, {1, 2}}) == 3));
    puts("ok");
}
