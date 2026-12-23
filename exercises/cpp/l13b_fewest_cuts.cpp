#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long fewestCuts(const string& s) {
    throw logic_error("todo");
}

int main() {
    CHECK((fewestCuts("aab") == 1));
    CHECK((fewestCuts("abccba") == 0));
    CHECK((fewestCuts("abcd") == 3));
    CHECK((fewestCuts("") == 0));
    CHECK((fewestCuts("noonabbad") == 2));
    puts("ok");
}
