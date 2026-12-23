#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long kthProduct(long long rows, long long cols, long long k) {
    long long lo = 1, hi = rows * cols;
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2, count = 0;
        for (long long i = 1; i <= rows; ++i) count += min(mid / i, cols);
        if (count >= k) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

int main() {
    CHECK((kthProduct(3, 3, 5) == 3));
    CHECK((kthProduct(2, 3, 6) == 6));
    CHECK((kthProduct(1, 1, 1) == 1));
    CHECK((kthProduct(4, 5, 10) == 6));
    CHECK((kthProduct(30000, 30000, 900000000) == 900000000));
    puts("ok");
}
