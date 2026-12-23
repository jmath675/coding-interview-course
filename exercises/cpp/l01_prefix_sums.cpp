#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long countSubarrays(const vector<int>& nums, long long k) { throw logic_error("todo"); }

int main() {
    CHECK(countSubarrays({1, 1, 1}, 2) == 2);
    CHECK(countSubarrays({3, 4, -7, 1, 3, 3, 1, -4}, 7) == 4);
    CHECK(countSubarrays({0, 0, 0}, 0) == 6);
    CHECK(countSubarrays({}, 0) == 0);
    puts("ok");
}
