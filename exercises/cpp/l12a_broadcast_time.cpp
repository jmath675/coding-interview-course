#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long broadcastTime(long long n, const vector<vector<long long>>& links, long long src) {
    throw logic_error("todo");
}

int main() {
    CHECK((broadcastTime(4, vector<vector<long long>>{{1, 0, 1}, {1, 2, 1}, {2, 3, 1}}, 1) == 2));
    CHECK((broadcastTime(2, vector<vector<long long>>{{0, 1, 5}}, 1) == -1));
    CHECK((broadcastTime(3, vector<vector<long long>>{{0, 1, 10}, {0, 2, 1}, {2, 1, 2}}, 0) == 3));
    CHECK((broadcastTime(1, vector<vector<long long>>{}, 0) == 0));
    CHECK((broadcastTime(2, vector<vector<long long>>{{0, 1, 5}, {0, 1, 3}}, 0) == 3));
    puts("ok");
}
