#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long countRectangles(const vector<vector<long long>>& grid, long long k) {
    throw logic_error("todo");
}

int main() {
    CHECK((countRectangles(vector<vector<long long>>{{1, 1}, {1, 1}}, 2) == 4));
    CHECK((countRectangles(vector<vector<long long>>{{0, 1, 0}, {1, 1, 1}, {0, 1, 0}}, 0) == 4));
    CHECK((countRectangles(vector<vector<long long>>{{1, -1}, {-1, 1}}, 0) == 5));
    CHECK((countRectangles(vector<vector<long long>>{{5}}, 5) == 1));
    CHECK((countRectangles(vector<vector<long long>>{{5}}, 0) == 0));
    puts("ok");
}
