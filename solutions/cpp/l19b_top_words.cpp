#include <bits/stdc++.h>
#include "check.h"
using namespace std;

vector<string> topWords(const string& text, long long k) {
    map<string, long long> counts;
    istringstream in(text);
    for (string word; in >> word;) {
        for (char& ch : word) ch = tolower((unsigned char)ch);
        ++counts[word];
    }
    vector<pair<long long, string>> ranked;
    for (auto& [word, count] : counts) ranked.push_back({-count, word});
    sort(ranked.begin(), ranked.end());
    vector<string> out;
    for (size_t i = 0; i < ranked.size() && (long long)i < k; ++i) out.push_back(ranked[i].second);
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
