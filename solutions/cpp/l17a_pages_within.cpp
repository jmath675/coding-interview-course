#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long pagesWithin(const vector<vector<long long>>& links, long long start, long long depth) {
    set<long long> seen{start};
    vector<long long> level{start};
    while (depth-- > 0 && !level.empty()) {
        vector<long long> next;
        for (long long page : level)
            for (long long link : links[page])
                if (seen.insert(link).second) next.push_back(link);
        level = std::move(next);
    }
    return seen.size();
}

int main() {
    CHECK((pagesWithin(vector<vector<long long>>{{1, 2}, {3}, {3}, {0}}, 0, 1) == 3));
    CHECK((pagesWithin(vector<vector<long long>>{{1, 2}, {3}, {3}, {0}}, 0, 2) == 4));
    CHECK((pagesWithin(vector<vector<long long>>{{0}}, 0, 5) == 1));
    CHECK((pagesWithin(vector<vector<long long>>{{1}, {}, {1}}, 2, 0) == 1));
    CHECK((pagesWithin(vector<vector<long long>>{{1}, {2}, {3}, {}}, 1, 9) == 3));
    puts("ok");
}
