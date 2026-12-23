#include <bits/stdc++.h>
#include "check.h"
using namespace std;

vector<string> complete(const vector<string>& words, const string& prefix) {
    set<string> ordered(words.begin(), words.end());
    vector<string> out;
    for (auto it = ordered.lower_bound(prefix);
         it != ordered.end() && out.size() < 3 && it->starts_with(prefix); ++it)
        out.push_back(*it);
    return out;
}

int main() {
    CHECK((complete(vector<string>{"car", "cat", "dog", "cab", "care"}, "ca") == vector<string>{"cab", "car", "care"}));
    CHECK((complete(vector<string>{"dog"}, "cat") == vector<string>{}));
    CHECK((complete(vector<string>{"a", "a", "ab"}, "a") == vector<string>{"a", "ab"}));
    CHECK((complete(vector<string>{}, "x") == vector<string>{}));
    CHECK((complete(vector<string>{"b", "a"}, "") == vector<string>{"a", "b"}));
    puts("ok");
}
