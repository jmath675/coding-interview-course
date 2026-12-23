#include <bits/stdc++.h>
#include "check.h"
using namespace std;

//@solution
long long countSubarrays(const vector<int>& nums, long long k) {
    unordered_map<long long, int> seen{{0, 1}};  // prefix sum -> times seen
    long long prefix = 0, total = 0;
    for (int x : nums) {
        prefix += x;
        if (auto it = seen.find(prefix - k); it != seen.end()) total += it->second;
        ++seen[prefix];                          // insert after the query
    }
    return total;
}
//@stub
long long countSubarrays(const vector<int>& nums, long long k) { throw logic_error("todo"); }
//@end

int main() {
    CHECK(countSubarrays({1, 1, 1}, 2) == 2);
    CHECK(countSubarrays({3, 4, -7, 1, 3, 3, 1, -4}, 7) == 4);
    CHECK(countSubarrays({0, 0, 0}, 0) == 6);
    CHECK(countSubarrays({}, 0) == 0);
    puts("ok");
}
