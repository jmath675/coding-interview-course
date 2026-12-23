#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long crawlTime(const vector<vector<long long>>& links, const vector<long long>& ms, long long workers) {
    using Fetch = pair<long long, long long>;      // end time, page
    priority_queue<Fetch, vector<Fetch>, greater<>> running;
    queue<long long> found;
    set<long long> seen{0};
    found.push(0);
    long long now = 0;
    while (!found.empty() || !running.empty()) {
        while (!found.empty() && (long long)running.size() < workers) {
            running.push({now + ms[found.front()], found.front()});
            found.pop();
        }
        now = running.top().first;
        while (!running.empty() && running.top().first == now) {
            long long page = running.top().second;
            running.pop();
            for (long long link : links[page])
                if (seen.insert(link).second) found.push(link);
        }
    }
    return now;
}

int main() {
    CHECK((crawlTime(vector<vector<long long>>{{1, 2}, {}, {}}, vector<long long>{10, 20, 30}, 2) == 40));
    CHECK((crawlTime(vector<vector<long long>>{{1, 2}, {}, {}}, vector<long long>{10, 20, 30}, 1) == 60));
    CHECK((crawlTime(vector<vector<long long>>{{}}, vector<long long>{7}, 3) == 7));
    CHECK((crawlTime(vector<vector<long long>>{{1, 2, 3}, {4}, {}, {}, {}}, vector<long long>{1, 5, 5, 1, 5}, 2) == 11));
    CHECK((crawlTime(vector<vector<long long>>{{1}, {0}}, vector<long long>{2, 3}, 4) == 5));
    puts("ok");
}
