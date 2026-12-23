#include <bits/stdc++.h>
#include "check.h"
using namespace std;

vector<long long> runLfu(long long capacity, const vector<vector<long long>>& ops) {
    struct Entry { long long value, uses; list<long long>::iterator where; };
    unordered_map<long long, Entry> entries;
    unordered_map<long long, list<long long>> groups;   // uses -> keys, oldest first
    long long least = 0;
    vector<long long> out;

    auto touch = [&](long long key) {
        Entry& e = entries[key];
        auto& from = groups[e.uses];
        auto& to = groups[e.uses + 1];
        to.splice(to.end(), from, e.where);
        if (from.empty() && least == e.uses) ++least;
        ++e.uses;
    };
    for (auto& op : ops) {
        long long key = op[1];
        auto it = entries.find(key);
        if (op[0] == 0) {
            out.push_back(it == entries.end() ? -1 : it->second.value);
            if (it != entries.end()) touch(key);
        } else if (it != entries.end()) {
            it->second.value = op[2];
            touch(key);
        } else if (capacity > 0) {
            if ((long long)entries.size() == capacity) {
                entries.erase(groups[least].front());
                groups[least].pop_front();
            }
            least = 1;
            groups[1].push_back(key);
            entries[key] = {op[2], 1, prev(groups[1].end())};
        }
    }
    return out;
}

int main() {
    CHECK((runLfu(2, vector<vector<long long>>{{1, 1, 10}, {1, 2, 20}, {0, 1}, {1, 3, 30}, {0, 2}, {0, 3}}) == vector<long long>{10, -1, 30}));
    CHECK((runLfu(2, vector<vector<long long>>{{1, 1, 1}, {1, 2, 2}, {0, 1}, {0, 2}, {1, 3, 3}, {0, 1}, {0, 2}}) == vector<long long>{1, 2, -1, 2}));
    CHECK((runLfu(0, vector<vector<long long>>{{1, 1, 1}, {0, 1}}) == vector<long long>{-1}));
    CHECK((runLfu(1, vector<vector<long long>>{{1, 1, 1}, {1, 1, 5}, {0, 1}, {1, 2, 2}, {0, 1}, {0, 2}}) == vector<long long>{5, -1, 2}));
    CHECK((runLfu(3, vector<vector<long long>>{}) == vector<long long>{}));
    puts("ok");
}
