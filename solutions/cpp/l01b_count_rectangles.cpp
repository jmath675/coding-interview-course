#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long countRectangles(const vector<vector<long long>>& grid, long long k) {
    long long total = 0;
    for (size_t top = 0; top < grid.size(); ++top) {
        vector<long long> columns(grid[0].size(), 0);
        for (size_t bottom = top; bottom < grid.size(); ++bottom) {
            unordered_map<long long, long long> seen{{0, 1}};
            long long prefix = 0;
            for (size_t c = 0; c < columns.size(); ++c) {
                columns[c] += grid[bottom][c];
                prefix += columns[c];
                if (auto it = seen.find(prefix - k); it != seen.end()) total += it->second;
                ++seen[prefix];
            }
        }
    }
    return total;
}

int main() {
    CHECK((countRectangles(vector<vector<long long>>{{1, 1}, {1, 1}}, 2) == 4));
    CHECK((countRectangles(vector<vector<long long>>{{0, 1, 0}, {1, 1, 1}, {0, 1, 0}}, 0) == 4));
    CHECK((countRectangles(vector<vector<long long>>{{1, -1}, {-1, 1}}, 0) == 5));
    CHECK((countRectangles(vector<vector<long long>>{{5}}, 5) == 1));
    CHECK((countRectangles(vector<vector<long long>>{{5}}, 0) == 0));
    puts("ok");
}
