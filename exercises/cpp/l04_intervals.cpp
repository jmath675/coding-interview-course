#include <bits/stdc++.h>
#include "check.h"
using namespace std;

int minRooms(const vector<pair<int, int>>& meetings) { throw logic_error("todo"); }

int main() {
    CHECK(minRooms({{0, 30}, {5, 10}, {15, 20}}) == 2);
    CHECK(minRooms({{7, 10}, {2, 4}}) == 1);
    CHECK(minRooms({{1, 5}, {5, 9}}) == 1);
    CHECK(minRooms({{1, 4}, {2, 5}, {3, 6}}) == 3);
    CHECK(minRooms({}) == 0);
    puts("ok");
}
