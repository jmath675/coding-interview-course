#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long buildTime(const vector<long long>& times, const vector<vector<long long>>& deps) {
    throw logic_error("todo");
}

int main() {
    CHECK((buildTime(vector<long long>{3, 2, 4}, vector<vector<long long>>{{2, 0}, {2, 1}}) == 7));
    CHECK((buildTime(vector<long long>{5, 1, 1}, vector<vector<long long>>{{1, 0}, {2, 1}}) == 7));
    CHECK((buildTime(vector<long long>{1, 1}, vector<vector<long long>>{{0, 1}, {1, 0}}) == -1));
    CHECK((buildTime(vector<long long>{4, 9}, vector<vector<long long>>{}) == 9));
    CHECK((buildTime(vector<long long>{}, vector<vector<long long>>{}) == 0));
    puts("ok");
}
