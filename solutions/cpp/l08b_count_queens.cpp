#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long countQueens(long long n) {
    vector<char> cols(n), up(2 * n), down(2 * n);
    function<long long(int)> place = [&](int r) -> long long {
        if (r == n) return 1;
        long long total = 0;
        for (int c = 0; c < n; ++c) {
            if (cols[c] || up[r + c] || down[r - c + n]) continue;
            cols[c] = up[r + c] = down[r - c + n] = 1;
            total += place(r + 1);
            cols[c] = up[r + c] = down[r - c + n] = 0;
        }
        return total;
    };
    return place(0);
}

int main() {
    CHECK((countQueens(4) == 2));
    CHECK((countQueens(1) == 1));
    CHECK((countQueens(2) == 0));
    CHECK((countQueens(6) == 4));
    CHECK((countQueens(8) == 92));
    puts("ok");
}
