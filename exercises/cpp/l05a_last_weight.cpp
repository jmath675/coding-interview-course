#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long lastWeight(const vector<long long>& weights) {
    throw logic_error("todo");
}

int main() {
    CHECK((lastWeight(vector<long long>{2, 7, 4, 1, 8, 1}) == 1));
    CHECK((lastWeight(vector<long long>{3, 3}) == 0));
    CHECK((lastWeight(vector<long long>{5}) == 5));
    CHECK((lastWeight(vector<long long>{}) == 0));
    CHECK((lastWeight(vector<long long>{10, 4, 2}) == 4));
    puts("ok");
}
