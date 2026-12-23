#include <bits/stdc++.h>
#include "check.h"
using namespace std;

//@solution
int editDistance(const string& a, const string& b) {
    vector<int> prev(b.size() + 1), cur(b.size() + 1);
    iota(prev.begin(), prev.end(), 0);           // turning "" into b[:j] takes j inserts
    for (size_t i = 1; i <= a.size(); ++i) {
        cur[0] = i;
        for (size_t j = 1; j <= b.size(); ++j) {
            if (a[i - 1] == b[j - 1]) cur[j] = prev[j - 1];
            else cur[j] = 1 + min({prev[j], cur[j - 1], prev[j - 1]});  // delete, insert, replace
        }
        swap(prev, cur);
    }
    return prev.back();
}
//@stub
int editDistance(const string& a, const string& b) { throw logic_error("todo"); }
//@end

int main() {
    CHECK(editDistance("horse", "ros") == 3);
    CHECK(editDistance("intention", "execution") == 5);
    CHECK(editDistance("", "abc") == 3);
    CHECK(editDistance("same", "same") == 0);
    puts("ok");
}
