#include <bits/stdc++.h>
#include "check.h"
using namespace std;

bool canFinish(long long n, const vector<vector<long long>>& deps) {
    throw logic_error("todo");
}

int main() {
    CHECK((canFinish(2, vector<vector<long long>>{{1, 0}}) == true));
    CHECK((canFinish(2, vector<vector<long long>>{{1, 0}, {0, 1}}) == false));
    CHECK((canFinish(3, vector<vector<long long>>{}) == true));
    CHECK((canFinish(4, vector<vector<long long>>{{1, 0}, {2, 1}, {3, 2}, {1, 3}}) == false));
    CHECK((canFinish(0, vector<vector<long long>>{}) == true));
    puts("ok");
}
