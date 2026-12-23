#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long countGroups(long long n, const vector<vector<long long>>& pairs) {
    vector<int> parent(n);
    iota(parent.begin(), parent.end(), 0);
    auto find = [&](int x) {
        while (parent[x] != x) x = parent[x] = parent[parent[x]];
        return x;
    };
    long long groups = n;
    for (auto& p : pairs) {
        int a = find(p[0]), b = find(p[1]);
        if (a != b) {
            parent[a] = b;
            --groups;
        }
    }
    return groups;
}

int main() {
    CHECK((countGroups(5, vector<vector<long long>>{{0, 1}, {1, 2}, {3, 4}}) == 2));
    CHECK((countGroups(3, vector<vector<long long>>{}) == 3));
    CHECK((countGroups(3, vector<vector<long long>>{{0, 1}, {1, 0}, {0, 0}}) == 2));
    CHECK((countGroups(4, vector<vector<long long>>{{0, 1}, {2, 3}, {1, 2}}) == 1));
    CHECK((countGroups(0, vector<vector<long long>>{}) == 0));
    puts("ok");
}
