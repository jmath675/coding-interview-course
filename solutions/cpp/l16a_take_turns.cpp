#include <bits/stdc++.h>
#include "check.h"
using namespace std;

vector<long long> takeTurns(const vector<vector<long long>>& lists) {
    size_t longest = 0;
    for (auto& l : lists) longest = max(longest, l.size());
    vector<long long> out;
    for (size_t i = 0; i < longest; ++i)
        for (auto& l : lists)
            if (i < l.size()) out.push_back(l[i]);
    return out;
}

int main() {
    CHECK((takeTurns(vector<vector<long long>>{{1, 2, 3}, {4}, {5, 6}}) == vector<long long>{1, 4, 5, 2, 6, 3}));
    CHECK((takeTurns(vector<vector<long long>>{{}, {7}}) == vector<long long>{7}));
    CHECK((takeTurns(vector<vector<long long>>{}) == vector<long long>{}));
    CHECK((takeTurns(vector<vector<long long>>{{1, 2}}) == vector<long long>{1, 2}));
    CHECK((takeTurns(vector<vector<long long>>{{}, {}}) == vector<long long>{}));
    puts("ok");
}
