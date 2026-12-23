#include <bits/stdc++.h>
#include "check.h"
using namespace std;

bool balanced(const string& text) {
    vector<char> expected;                         // the closers we are waiting for
    for (char ch : text) {
        if (ch == '(') expected.push_back(')');
        else if (ch == '[') expected.push_back(']');
        else if (ch == '{') expected.push_back('}');
        else if (ch == ')' || ch == ']' || ch == '}') {
            if (expected.empty() || expected.back() != ch) return false;
            expected.pop_back();
        }
    }
    return expected.empty();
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
