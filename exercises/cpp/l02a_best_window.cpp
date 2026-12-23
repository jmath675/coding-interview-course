#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long bestWindow(const vector<long long>& nums, long long k) {
    throw logic_error("todo");
}

int main() {
    CHECK((bestWindow(vector<long long>{2, 1, 5, 1, 3, 2}, 3) == 9));
    CHECK((bestWindow(vector<long long>{-5, -2, -3}, 1) == -2));
    CHECK((bestWindow(vector<long long>{4}, 1) == 4));
    CHECK((bestWindow(vector<long long>{1, 2, 3}, 3) == 6));
    CHECK((bestWindow(vector<long long>{-1, -1, 5, -9}, 2) == 4));
    puts("ok");
}
