#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long bestWindow(const vector<long long>& nums, long long k) {
    long long window = accumulate(nums.begin(), nums.begin() + k, 0LL), best = window;
    for (size_t i = k; i < nums.size(); ++i) {
        window += nums[i] - nums[i - k];
        best = max(best, window);
    }
    return best;
}

int main() {
    CHECK((bestWindow(vector<long long>{2, 1, 5, 1, 3, 2}, 3) == 9));
    CHECK((bestWindow(vector<long long>{-5, -2, -3}, 1) == -2));
    CHECK((bestWindow(vector<long long>{4}, 1) == 4));
    CHECK((bestWindow(vector<long long>{1, 2, 3}, 3) == 6));
    CHECK((bestWindow(vector<long long>{-1, -1, 5, -9}, 2) == 4));
    puts("ok");
}
