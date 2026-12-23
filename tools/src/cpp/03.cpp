#include <bits/stdc++.h>
#include "check.h"
using namespace std;

//@solution
long long minCapacity(const vector<int>& weights, int days) {
    auto fits = [&](long long cap) {
        int used = 1;
        long long load = 0;
        for (int w : weights) {
            if (load + w > cap) { ++used; load = 0; }
            load += w;
        }
        return used <= days;
    };
    long long lo = *max_element(weights.begin(), weights.end());
    long long hi = accumulate(weights.begin(), weights.end(), 0LL);  // hi always works
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (fits(mid)) hi = mid;                 // mid may be the answer, keep it
        else lo = mid + 1;
    }
    return lo;
}
//@stub
long long minCapacity(const vector<int>& weights, int days) { throw logic_error("todo"); }
//@end

int main() {
    CHECK(minCapacity({1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 5) == 15);
    CHECK(minCapacity({3, 2, 2, 4, 1, 4}, 3) == 6);
    CHECK(minCapacity({1, 2, 3, 1, 1}, 4) == 3);
    CHECK(minCapacity({7}, 1) == 7);
    puts("ok");
}
