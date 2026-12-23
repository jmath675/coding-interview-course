#include <bits/stdc++.h>
#include "check.h"
using namespace std;

vector<string> topWords(const string& text, long long k) {
    vector<string> words{""};
    for (char ch : text) {
        if (ch == ' ') words.push_back("");
        else words.back() += ch;
    }
    vector<pair<long long, string>> ranked;
    for (auto& word : words) {
        pair<long long, string> entry{count(words.begin(), words.end(), word), word};
        if (find(ranked.begin(), ranked.end(), entry) == ranked.end()) ranked.push_back(entry);
    }
    sort(ranked.rbegin(), ranked.rend());
    vector<string> out;
    for (long long i = 0; i < k; ++i) out.push_back(ranked.at(i).second);
    return out;
}

int main() {
    CHECK((topWords("the cat the dog", 2) == vector<string>{"the", "cat"}));
    CHECK((topWords("b a", 2) == vector<string>{"a", "b"}));
    CHECK((topWords("The the  THE end", 1) == vector<string>{"the"}));
    CHECK((topWords("one", 5) == vector<string>{"one"}));
    CHECK((topWords("", 3) == vector<string>{}));
    CHECK((topWords("x  y  x", 3) == vector<string>{"x", "y"}));
    puts("ok");
}
