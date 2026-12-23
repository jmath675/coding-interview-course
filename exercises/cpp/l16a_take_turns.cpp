#include <bits/stdc++.h>
#include "check.h"
using namespace std;

vector<long long> takeTurns(const vector<vector<long long>>& lists) {
    throw logic_error("todo");
}

int main() {
    CHECK((takeTurns(vector<vector<long long>>{{1, 2, 3}, {4}, {5, 6}}) == vector<long long>{1, 4, 5, 2, 6, 3}));
    CHECK((takeTurns(vector<vector<long long>>{{}, {7}}) == vector<long long>{7}));
    CHECK((takeTurns(vector<vector<long long>>{}) == vector<long long>{}));
    CHECK((takeTurns(vector<vector<long long>>{{1, 2}}) == vector<long long>{1, 2}));
    CHECK((takeTurns(vector<vector<long long>>{{}, {}}) == vector<long long>{}));
    puts("ok");
}
