#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long lowestPass(const vector<vector<long long>>& heights) {
    throw logic_error("todo");
}

int main() {
    CHECK((lowestPass(vector<vector<long long>>{{0, 2}, {1, 3}}) == 3));
    CHECK((lowestPass(vector<vector<long long>>{{1, 9, 1}, {1, 9, 1}, {1, 1, 1}}) == 1));
    CHECK((lowestPass(vector<vector<long long>>{{5}}) == 5));
    CHECK((lowestPass(vector<vector<long long>>{{1, 8, 2}, {7, 9, 2}, {3, 3, 1}}) == 7));
    CHECK((lowestPass(vector<vector<long long>>{{3, 1}, {1, 2}}) == 3));
    puts("ok");
}
