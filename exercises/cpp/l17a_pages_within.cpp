#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long pagesWithin(const vector<vector<long long>>& links, long long start, long long depth) {
    throw logic_error("todo");
}

int main() {
    CHECK((pagesWithin(vector<vector<long long>>{{1, 2}, {3}, {3}, {0}}, 0, 1) == 3));
    CHECK((pagesWithin(vector<vector<long long>>{{1, 2}, {3}, {3}, {0}}, 0, 2) == 4));
    CHECK((pagesWithin(vector<vector<long long>>{{0}}, 0, 5) == 1));
    CHECK((pagesWithin(vector<vector<long long>>{{1}, {}, {1}}, 2, 0) == 1));
    CHECK((pagesWithin(vector<vector<long long>>{{1}, {2}, {3}, {}}, 1, 9) == 3));
    puts("ok");
}
