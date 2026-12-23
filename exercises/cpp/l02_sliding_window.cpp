#include <bits/stdc++.h>
#include "check.h"
using namespace std;

int longestKDistinct(const string& s, int k) { throw logic_error("todo"); }

int main() {
    CHECK(longestKDistinct("eceba", 2) == 3);
    CHECK(longestKDistinct("aa", 1) == 2);
    CHECK(longestKDistinct("abaccc", 2) == 4);
    CHECK(longestKDistinct("abc", 0) == 0);
    CHECK(longestKDistinct("", 3) == 0);
    puts("ok");
}
