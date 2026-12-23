#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long treeHeight(const vector<long long>& parents) {
    throw logic_error("todo");
}

int main() {
    CHECK((treeHeight(vector<long long>{-1, 0, 0, 1}) == 3));
    CHECK((treeHeight(vector<long long>{-1}) == 1));
    CHECK((treeHeight(vector<long long>{1, 2, -1}) == 3));
    CHECK((treeHeight(vector<long long>{3, 3, 3, -1}) == 2));
    CHECK((treeHeight(vector<long long>{}) == 0));
    puts("ok");
}
