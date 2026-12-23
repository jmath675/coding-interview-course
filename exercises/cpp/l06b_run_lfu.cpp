#include <bits/stdc++.h>
#include "check.h"
using namespace std;

vector<long long> runLfu(long long capacity, const vector<vector<long long>>& ops) {
    throw logic_error("todo");
}

int main() {
    CHECK((runLfu(2, vector<vector<long long>>{{1, 1, 10}, {1, 2, 20}, {0, 1}, {1, 3, 30}, {0, 2}, {0, 3}}) == vector<long long>{10, -1, 30}));
    CHECK((runLfu(2, vector<vector<long long>>{{1, 1, 1}, {1, 2, 2}, {0, 1}, {0, 2}, {1, 3, 3}, {0, 1}, {0, 2}}) == vector<long long>{1, 2, -1, 2}));
    CHECK((runLfu(0, vector<vector<long long>>{{1, 1, 1}, {0, 1}}) == vector<long long>{-1}));
    CHECK((runLfu(1, vector<vector<long long>>{{1, 1, 1}, {1, 1, 5}, {0, 1}, {1, 2, 2}, {0, 1}, {0, 2}}) == vector<long long>{5, -1, 2}));
    CHECK((runLfu(3, vector<vector<long long>>{}) == vector<long long>{}));
    puts("ok");
}
