#include <bits/stdc++.h>
#include "check.h"
using namespace std;

vector<vector<long long>> skyline(const vector<vector<long long>>& buildings) {
    throw logic_error("todo");
}

int main() {
    CHECK((skyline(vector<vector<long long>>{{2, 9, 10}, {3, 7, 15}, {5, 12, 12}}) == vector<vector<long long>>{{2, 10}, {3, 15}, {7, 12}, {12, 0}}));
    CHECK((skyline(vector<vector<long long>>{{0, 2, 3}, {2, 5, 3}}) == vector<vector<long long>>{{0, 3}, {5, 0}}));
    CHECK((skyline(vector<vector<long long>>{{1, 3, 4}, {5, 6, 1}}) == vector<vector<long long>>{{1, 4}, {3, 0}, {5, 1}, {6, 0}}));
    CHECK((skyline(vector<vector<long long>>{}) == vector<vector<long long>>{}));
    CHECK((skyline(vector<vector<long long>>{{1, 5, 2}, {1, 5, 7}}) == vector<vector<long long>>{{1, 7}, {5, 0}}));
    puts("ok");
}
