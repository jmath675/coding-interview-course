#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long countIslands(const vector<vector<long long>>& grid) {
    throw logic_error("todo");
}

int main() {
    CHECK((countIslands(vector<vector<long long>>{{1, 1, 0}, {0, 0, 0}, {0, 1, 1}}) == 2));
    CHECK((countIslands(vector<vector<long long>>{{1, 0}, {0, 1}}) == 2));
    CHECK((countIslands(vector<vector<long long>>{{0, 0}}) == 0));
    CHECK((countIslands(vector<vector<long long>>{{1}}) == 1));
    CHECK((countIslands(vector<vector<long long>>{{1, 1, 1}, {1, 0, 1}, {1, 1, 1}}) == 1));
    puts("ok");
}
