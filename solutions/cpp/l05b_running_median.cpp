#include <bits/stdc++.h>
#include "check.h"
using namespace std;

vector<long long> runningMedian(const vector<long long>& nums) {
    priority_queue<long long> low;
    priority_queue<long long, vector<long long>, greater<>> high;
    vector<long long> out;
    for (long long x : nums) {
        low.push(x);
        high.push(low.top());
        low.pop();
        if (high.size() > low.size()) {
            low.push(high.top());
            high.pop();
        }
        out.push_back(low.size() > high.size() ? 2 * low.top() : low.top() + high.top());
    }
    return out;
}

int main() {
    CHECK((runningMedian(vector<long long>{5, 2, 8}) == vector<long long>{10, 7, 10}));
    CHECK((runningMedian(vector<long long>{1, 1, 1, 1}) == vector<long long>{2, 2, 2, 2}));
    CHECK((runningMedian(vector<long long>{3}) == vector<long long>{6}));
    CHECK((runningMedian(vector<long long>{}) == vector<long long>{}));
    CHECK((runningMedian(vector<long long>{4, 3, 2, 1}) == vector<long long>{8, 7, 6, 5}));
    puts("ok");
}
