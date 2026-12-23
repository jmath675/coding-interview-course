#include <bits/stdc++.h>
#include "check.h"
using namespace std;

int editDistance(const string& a, const string& b) { throw logic_error("todo"); }

int main() {
    CHECK(editDistance("horse", "ros") == 3);
    CHECK(editDistance("intention", "execution") == 5);
    CHECK(editDistance("", "abc") == 3);
    CHECK(editDistance("same", "same") == 0);
    puts("ok");
}
