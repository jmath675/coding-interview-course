#include <bits/stdc++.h>
#include "check.h"
using namespace std;

vector<long long> resumeTurns(const vector<vector<long long>>& lists, long long skip, long long take) {
    throw logic_error("todo");
}

int main() {
    CHECK((resumeTurns(vector<vector<long long>>{{1, 2, 3}, {4}, {5, 6}}, 2, 3) == vector<long long>{5, 2, 6}));
    CHECK((resumeTurns(vector<vector<long long>>{{1, 2, 3}, {4}, {5, 6}}, 0, 99) == vector<long long>{1, 4, 5, 2, 6, 3}));
    CHECK((resumeTurns(vector<vector<long long>>{{1, 2, 3}, {4}, {5, 6}}, 6, 2) == vector<long long>{}));
    CHECK((resumeTurns(vector<vector<long long>>{}, 0, 5) == vector<long long>{}));
    CHECK((resumeTurns(vector<vector<long long>>{{1, 2, 3, 4}, {}}, 3, 1) == vector<long long>{4}));
    puts("ok");
}
