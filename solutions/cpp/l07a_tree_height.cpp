#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long treeHeight(const vector<long long>& parents) {
    vector<vector<int>> children(parents.size());
    vector<int> level;
    for (size_t node = 0; node < parents.size(); ++node) {
        if (parents[node] == -1) level.push_back(node);
        else children[parents[node]].push_back(node);
    }
    long long height = 0;
    for (; !level.empty(); ++height) {
        vector<int> next;
        for (int node : level) next.insert(next.end(), children[node].begin(), children[node].end());
        level = std::move(next);
    }
    return height;
}

int main() {
    CHECK((treeHeight(vector<long long>{-1, 0, 0, 1}) == 3));
    CHECK((treeHeight(vector<long long>{-1}) == 1));
    CHECK((treeHeight(vector<long long>{1, 2, -1}) == 3));
    CHECK((treeHeight(vector<long long>{3, 3, 3, -1}) == 2));
    CHECK((treeHeight(vector<long long>{}) == 0));
    puts("ok");
}
