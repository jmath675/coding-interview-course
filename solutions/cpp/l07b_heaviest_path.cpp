#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long heaviestPath(const vector<long long>& values, const vector<long long>& left, const vector<long long>& right) {
    long long best = values[0];
    function<long long(long long)> down = [&](long long i) -> long long {
        if (i == -1) return 0;
        long long l = max(0LL, down(left[i])), r = max(0LL, down(right[i]));
        best = max(best, values[i] + l + r);
        return values[i] + max(l, r);
    };
    down(0);
    return best;
}

int main() {
    CHECK((heaviestPath(vector<long long>{1, 2, 3}, vector<long long>{1, -1, -1}, vector<long long>{2, -1, -1}) == 6));
    CHECK((heaviestPath(vector<long long>{-10, 9, 20, 15, 7}, vector<long long>{1, -1, 3, -1, -1}, vector<long long>{2, -1, 4, -1, -1}) == 42));
    CHECK((heaviestPath(vector<long long>{-3}, vector<long long>{-1}, vector<long long>{-1}) == -3));
    CHECK((heaviestPath(vector<long long>{2, -1}, vector<long long>{1, -1}, vector<long long>{-1, -1}) == 2));
    CHECK((heaviestPath(vector<long long>{-2, -5, -1}, vector<long long>{1, -1, -1}, vector<long long>{2, -1, -1}) == -1));
    puts("ok");
}
