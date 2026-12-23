#include <bits/stdc++.h>
#include "check.h"
using namespace std;

vector<long long> islandsOverTime(long long rows, long long cols, const vector<vector<long long>>& adds) {
    throw logic_error("todo");
}

int main() {
    CHECK((islandsOverTime(3, 3, vector<vector<long long>>{{0, 0}, {0, 1}, {1, 2}, {2, 1}}) == vector<long long>{1, 1, 2, 3}));
    CHECK((islandsOverTime(3, 3, vector<vector<long long>>{{0, 1}, {1, 0}, {1, 2}, {2, 1}, {1, 1}}) == vector<long long>{1, 2, 3, 4, 1}));
    CHECK((islandsOverTime(1, 1, vector<vector<long long>>{{0, 0}, {0, 0}}) == vector<long long>{1, 1}));
    CHECK((islandsOverTime(2, 2, vector<vector<long long>>{}) == vector<long long>{}));
    CHECK((islandsOverTime(1, 3, vector<vector<long long>>{{0, 0}, {0, 2}, {0, 1}}) == vector<long long>{1, 2, 1}));
    puts("ok");
}
