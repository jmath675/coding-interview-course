#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long cacheHits(const vector<long long>& requests, long long capacity) {
    throw logic_error("todo");
}

int main() {
    CHECK((cacheHits(vector<long long>{1, 2, 1, 3, 2}, 2) == 1));
    CHECK((cacheHits(vector<long long>{1, 1, 1}, 1) == 2));
    CHECK((cacheHits(vector<long long>{1, 2, 3, 1, 2, 3}, 3) == 3));
    CHECK((cacheHits(vector<long long>{1, 1}, 0) == 0));
    CHECK((cacheHits(vector<long long>{}, 4) == 0));
    puts("ok");
}
