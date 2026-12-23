#include <bits/stdc++.h>
#include "check.h"
using namespace std;

bool matches(const string& text, const string& pattern) {
    throw logic_error("todo");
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
