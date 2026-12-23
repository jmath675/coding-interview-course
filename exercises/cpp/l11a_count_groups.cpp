#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long countGroups(long long n, const vector<vector<long long>>& pairs) {
    throw logic_error("todo");
}

int main() {
    CHECK((countGroups(5, vector<vector<long long>>{{0, 1}, {1, 2}, {3, 4}}) == 2));
    CHECK((countGroups(3, vector<vector<long long>>{}) == 3));
    CHECK((countGroups(3, vector<vector<long long>>{{0, 1}, {1, 0}, {0, 0}}) == 2));
    CHECK((countGroups(4, vector<vector<long long>>{{0, 1}, {2, 3}, {1, 2}}) == 1));
    CHECK((countGroups(0, vector<vector<long long>>{}) == 0));
    puts("ok");
}
