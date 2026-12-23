#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long firstAtLeast(const vector<long long>& nums, long long x) {
    size_t lo = 0, hi = nums.size();
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (nums[mid] >= x) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

int main() {
    CHECK((firstAtLeast(vector<long long>{1, 3, 3, 7}, 3) == 1));
    CHECK((firstAtLeast(vector<long long>{1, 3, 3, 7}, 4) == 3));
    CHECK((firstAtLeast(vector<long long>{1, 3, 3, 7}, 9) == 4));
    CHECK((firstAtLeast(vector<long long>{1, 3, 3, 7}, 0) == 0));
    CHECK((firstAtLeast(vector<long long>{}, 5) == 0));
    puts("ok");
}
