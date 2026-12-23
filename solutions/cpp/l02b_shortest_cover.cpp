#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long shortestCover(const string& s, const string& need) {
    unordered_map<char, int> want;
    for (char ch : need) ++want[ch];
    size_t missing = need.size(), left = 0, best = 0;
    for (size_t right = 0; right < s.size(); ++right) {
        if (want[s[right]]-- > 0) --missing;      // below zero means a spare
        while (missing == 0) {
            size_t size = right - left + 1;
            best = best == 0 ? size : min(best, size);
            if (++want[s[left++]] > 0) ++missing;
        }
    }
    return best;
}

int main() {
    CHECK((shortestCover("ADOBECODEBANC", "ABC") == 4));
    CHECK((shortestCover("aa", "aa") == 2));
    CHECK((shortestCover("a", "aa") == 0));
    CHECK((shortestCover("xyz", "q") == 0));
    CHECK((shortestCover("bba", "ab") == 2));
    puts("ok");
}
