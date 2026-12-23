#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long shortestCover(const string& s, const string& need) {
    throw logic_error("todo");
}

int main() {
    CHECK((shortestCover("ADOBECODEBANC", "ABC") == 4));
    CHECK((shortestCover("aa", "aa") == 2));
    CHECK((shortestCover("a", "aa") == 0));
    CHECK((shortestCover("xyz", "q") == 0));
    CHECK((shortestCover("bba", "ab") == 2));
    puts("ok");
}
