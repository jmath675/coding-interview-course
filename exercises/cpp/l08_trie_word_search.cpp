#include <bits/stdc++.h>
#include "check.h"
using namespace std;

vector<string> findWords(vector<string> board, const vector<string>& words) { throw logic_error("todo"); }

int main() {
    using V = vector<string>;
    CHECK((findWords({"oaan", "etae", "ihkr", "iflv"}, {"oath", "pea", "eat", "rain"}) == V{"eat", "oath"}));
    CHECK(findWords({"ab", "cd"}, {"abcb"}).empty());
    CHECK((findWords({"aa"}, {"a", "aa", "aaa"}) == V{"a", "aa"}));
    CHECK(findWords(V{}, V{"a"}).empty());
    puts("ok");
}
