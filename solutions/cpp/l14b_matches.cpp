#include <bits/stdc++.h>
#include "check.h"
using namespace std;

bool matches(const string& text, const string& pattern) {
    size_t n = pattern.size();
    vector<char> row(n + 1, 0), next(n + 1, 0);
    row[0] = 1;                                    // row[j]: "" against pattern[:j]
    for (size_t j = 1; j <= n; ++j) row[j] = row[j - 1] && pattern[j - 1] == '*';
    for (char ch : text) {
        next[0] = 0;
        for (size_t j = 1; j <= n; ++j) {
            char p = pattern[j - 1];
            next[j] = p == '*' ? (next[j - 1] || row[j]) : (row[j - 1] && (p == '?' || p == ch));
        }
        swap(row, next);
    }
    return row[n];
}

int main() {
    CHECK((matches("adceb", "*a*b") == true));
    CHECK((matches("cb", "?a") == false));
    CHECK((matches("", "*") == true));
    CHECK((matches("", "?") == false));
    CHECK((matches("acdcb", "a*c?b") == false));
    CHECK((matches("aa", "a") == false));
    puts("ok");
}
