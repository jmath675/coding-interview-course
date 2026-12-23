#include <bits/stdc++.h>
#include "check.h"
using namespace std;

vector<long long> islandsOverTime(long long rows, long long cols, const vector<vector<long long>>& adds) {
    vector<int> parent(rows * cols, -1);           // -1 is water
    auto find = [&](int x) {
        while (parent[x] != x) x = parent[x] = parent[parent[x]];
        return x;
    };
    constexpr int D[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    vector<long long> out;
    long long islands = 0;
    for (auto& add : adds) {
        int here = add[0] * cols + add[1];
        if (parent[here] == -1) {
            parent[here] = here;
            ++islands;
            for (auto [dr, dc] : D) {
                long long r = add[0] + dr, c = add[1] + dc;
                if (r < 0 || r >= rows || c < 0 || c >= cols || parent[r * cols + c] == -1) continue;
                int a = find(r * cols + c), b = find(here);
                if (a != b) {
                    parent[a] = b;
                    --islands;
                }
            }
        }
        out.push_back(islands);
    }
    return out;
}

int main() {
    CHECK((islandsOverTime(3, 3, vector<vector<long long>>{{0, 0}, {0, 1}, {1, 2}, {2, 1}}) == vector<long long>{1, 1, 2, 3}));
    CHECK((islandsOverTime(3, 3, vector<vector<long long>>{{0, 1}, {1, 0}, {1, 2}, {2, 1}, {1, 1}}) == vector<long long>{1, 2, 3, 4, 1}));
    CHECK((islandsOverTime(1, 1, vector<vector<long long>>{{0, 0}, {0, 0}}) == vector<long long>{1, 1}));
    CHECK((islandsOverTime(2, 2, vector<vector<long long>>{}) == vector<long long>{}));
    CHECK((islandsOverTime(1, 3, vector<vector<long long>>{{0, 0}, {0, 2}, {0, 1}}) == vector<long long>{1, 2, 1}));
    puts("ok");
}
