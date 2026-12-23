#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long lastWeight(const vector<long long>& weights) {
    priority_queue<long long> heap(weights.begin(), weights.end());
    while (heap.size() > 1) {
        long long a = heap.top(); heap.pop();
        long long b = heap.top(); heap.pop();
        if (a != b) heap.push(a - b);
    }
    return heap.empty() ? 0 : heap.top();
}

int main() {
    CHECK((lastWeight(vector<long long>{2, 7, 4, 1, 8, 1}) == 1));
    CHECK((lastWeight(vector<long long>{3, 3}) == 0));
    CHECK((lastWeight(vector<long long>{5}) == 5));
    CHECK((lastWeight(vector<long long>{}) == 0));
    CHECK((lastWeight(vector<long long>{10, 4, 2}) == 4));
    puts("ok");
}
