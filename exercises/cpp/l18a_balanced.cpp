#include <bits/stdc++.h>
#include "check.h"
using namespace std;

bool balanced(const string& text) {
    throw logic_error("todo");
}

int main() {
    CHECK((balanced("a(b[c]{d})") == true));
    CHECK((balanced("(]") == false));
    CHECK((balanced("((") == false));
    CHECK((balanced(")") == false));
    CHECK((balanced("") == true));
    CHECK((balanced("([)]") == false));
    puts("ok");
}
