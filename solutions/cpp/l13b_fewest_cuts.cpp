#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long fewestCuts(const string& s) {
    int n = s.size();
    vector<int> cuts(n + 1);                       // cuts[i]: answer for the first i characters
    iota(cuts.begin(), cuts.end(), -1);
    for (int centre = 0; centre < n; ++centre)
        for (int extra : {0, 1})
            for (int lo = centre, hi = centre + extra; lo >= 0 && hi < n && s[lo] == s[hi]; --lo, ++hi)
                cuts[hi + 1] = min(cuts[hi + 1], cuts[lo] + 1);
    return max(cuts[n], 0);
}

int main() {
    CHECK((fewestCuts("aab") == 1));
    CHECK((fewestCuts("abccba") == 0));
    CHECK((fewestCuts("abcd") == 3));
    CHECK((fewestCuts("") == 0));
    CHECK((fewestCuts("noonabbad") == 2));
    puts("ok");
}
