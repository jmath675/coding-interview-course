#include <bits/stdc++.h>
#include "check.h"
using namespace std;

bool pairExists(const vector<long long>& nums, long long target) {
    unordered_set<long long> seen;
    for (long long x : nums) {
        if (seen.count(target - x)) return true;
        seen.insert(x);
    }
    return false;
}

int main() {
    CHECK((pairExists(vector<long long>{2, 7, 11, 15}, 9) == true));
    CHECK((pairExists(vector<long long>{3, 1}, 6) == false));
    CHECK((pairExists(vector<long long>{3, 3}, 6) == true));
    CHECK((pairExists(vector<long long>{}, 0) == false));
    CHECK((pairExists(vector<long long>{-4, 1, 9, 4}, 0) == true));
    puts("ok");
}
