#include <bits/stdc++.h>
#include "check.h"
using namespace std;

vector<long long> runningMedian(const vector<long long>& nums) {
    throw logic_error("todo");
}

int main() {
    CHECK((runningMedian(vector<long long>{5, 2, 8}) == vector<long long>{10, 7, 10}));
    CHECK((runningMedian(vector<long long>{1, 1, 1, 1}) == vector<long long>{2, 2, 2, 2}));
    CHECK((runningMedian(vector<long long>{3}) == vector<long long>{6}));
    CHECK((runningMedian(vector<long long>{}) == vector<long long>{}));
    CHECK((runningMedian(vector<long long>{4, 3, 2, 1}) == vector<long long>{8, 7, 6, 5}));
    puts("ok");
}
