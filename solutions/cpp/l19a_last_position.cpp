#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long lastPosition(const vector<long long>& nums, long long x) {
    size_t lo = 0, hi = nums.size();
    while (lo < hi) {                              // find the first value greater than x
        size_t mid = lo + (hi - lo) / 2;
        if (nums[mid] > x) hi = mid;
        else lo = mid + 1;
    }
    return lo > 0 && nums[lo - 1] == x ? (long long)lo - 1 : -1;
}

int main() {
    CHECK((lastPosition(vector<long long>{1, 2, 2, 2, 5}, 2) == 3));
    CHECK((lastPosition(vector<long long>{5}, 5) == 0));
    CHECK((lastPosition(vector<long long>{1, 3}, 2) == -1));
    CHECK((lastPosition(vector<long long>{}, 1) == -1));
    CHECK((lastPosition(vector<long long>{1, 2, 3}, 3) == 2));
    CHECK((lastPosition(vector<long long>{2, 3}, 1) == -1));
    puts("ok");
}
