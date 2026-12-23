#include <bits/stdc++.h>
#include "check.h"
using namespace std;

//@solution
int longestKDistinct(const string& s, int k) {
    unordered_map<char, int> count;
    int left = 0, best = 0;
    for (int right = 0; right < (int)s.size(); ++right) {
        ++count[s[right]];
        while ((int)count.size() > k) {          // shrink until valid again
            auto it = count.find(s[left++]);
            if (--it->second == 0) count.erase(it);
        }
        best = max(best, right - left + 1);
    }
    return best;
}
//@stub
int longestKDistinct(const string& s, int k) { throw logic_error("todo"); }
//@end

int main() {
    CHECK(longestKDistinct("eceba", 2) == 3);
    CHECK(longestKDistinct("aa", 1) == 2);
    CHECK(longestKDistinct("abaccc", 2) == 4);
    CHECK(longestKDistinct("abc", 0) == 0);
    CHECK(longestKDistinct("", 3) == 0);
    puts("ok");
}
