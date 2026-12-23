#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long bestLoot(const vector<long long>& amounts) {
    long long before = 0, best = 0;
    for (long long x : amounts) {
        long long next = max(best, before + x);
        before = best;
        best = next;
    }
    return best;
}

int main() {
    CHECK((bestLoot(vector<long long>{2, 7, 9, 3, 1}) == 12));
    CHECK((bestLoot(vector<long long>{2, 1, 1, 2}) == 4));
    CHECK((bestLoot(vector<long long>{5}) == 5));
    CHECK((bestLoot(vector<long long>{}) == 0));
    CHECK((bestLoot(vector<long long>{4, 10, 3}) == 10));
    puts("ok");
}
