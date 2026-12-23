#include <bits/stdc++.h>
#include "check.h"
using namespace std;

int spreadTime(vector<vector<int>> grid) { throw logic_error("todo"); }

int main() {
    CHECK(spreadTime({{2, 1, 1}, {1, 1, 0}, {0, 1, 1}}) == 4);
    CHECK(spreadTime({{2, 1, 1}, {0, 1, 1}, {1, 0, 1}}) == -1);
    CHECK(spreadTime({{0, 2}}) == 0);
    CHECK(spreadTime({{2, 1, 1, 1, 2}}) == 2);
    CHECK(spreadTime(vector<vector<int>>{vector<int>{1}}) == -1);
    puts("ok");
}
