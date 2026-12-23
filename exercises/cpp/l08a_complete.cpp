#include <bits/stdc++.h>
#include "check.h"
using namespace std;

vector<string> complete(const vector<string>& words, const string& prefix) {
    throw logic_error("todo");
}

int main() {
    CHECK((complete(vector<string>{"car", "cat", "dog", "cab", "care"}, "ca") == vector<string>{"cab", "car", "care"}));
    CHECK((complete(vector<string>{"dog"}, "cat") == vector<string>{}));
    CHECK((complete(vector<string>{"a", "a", "ab"}, "a") == vector<string>{"a", "ab"}));
    CHECK((complete(vector<string>{}, "x") == vector<string>{}));
    CHECK((complete(vector<string>{"b", "a"}, "") == vector<string>{"a", "b"}));
    puts("ok");
}
