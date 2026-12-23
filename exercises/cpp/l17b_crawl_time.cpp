#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long crawlTime(const vector<vector<long long>>& links, const vector<long long>& ms, long long workers) {
    throw logic_error("todo");
}

int main() {
    CHECK((crawlTime(vector<vector<long long>>{{1, 2}, {}, {}}, vector<long long>{10, 20, 30}, 2) == 40));
    CHECK((crawlTime(vector<vector<long long>>{{1, 2}, {}, {}}, vector<long long>{10, 20, 30}, 1) == 60));
    CHECK((crawlTime(vector<vector<long long>>{{}}, vector<long long>{7}, 3) == 7));
    CHECK((crawlTime(vector<vector<long long>>{{1, 2, 3}, {4}, {}, {}, {}}, vector<long long>{1, 5, 5, 1, 5}, 2) == 11));
    CHECK((crawlTime(vector<vector<long long>>{{1}, {0}}, vector<long long>{2, 3}, 4) == 5));
    puts("ok");
}
