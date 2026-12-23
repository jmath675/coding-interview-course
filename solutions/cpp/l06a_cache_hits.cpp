#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long cacheHits(const vector<long long>& requests, long long capacity) {
    vector<long long> cached;                      // oldest first
    long long hits = 0;
    for (long long key : requests) {
        auto it = find(cached.begin(), cached.end(), key);
        if (it != cached.end()) {
            ++hits;
            cached.erase(it);
        } else if ((long long)cached.size() == capacity) {
            if (capacity == 0) continue;
            cached.erase(cached.begin());
        }
        cached.push_back(key);
    }
    return hits;
}

int main() {
    CHECK((cacheHits(vector<long long>{1, 2, 1, 3, 2}, 2) == 1));
    CHECK((cacheHits(vector<long long>{1, 1, 1}, 1) == 2));
    CHECK((cacheHits(vector<long long>{1, 2, 3, 1, 2, 3}, 3) == 3));
    CHECK((cacheHits(vector<long long>{1, 1}, 0) == 0));
    CHECK((cacheHits(vector<long long>{}, 4) == 0));
    puts("ok");
}
