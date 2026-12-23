#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long countRoutes(const vector<vector<long long>>& grid) {
    throw logic_error("todo");
}

int main() {
    CHECK((countRoutes(vector<vector<long long>>{{0, 0, 0}, {0, 1, 0}, {0, 0, 0}}) == 2));
    CHECK((countRoutes(vector<vector<long long>>{{0, 0}, {0, 0}}) == 2));
    CHECK((countRoutes(vector<vector<long long>>{{1}}) == 0));
    CHECK((countRoutes(vector<vector<long long>>{{0}}) == 1));
    CHECK((countRoutes(vector<vector<long long>>{{0, 1}, {1, 0}}) == 0));
    puts("ok");
}
