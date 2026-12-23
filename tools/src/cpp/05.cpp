#include <bits/stdc++.h>
#include "check.h"
using namespace std;

//@solution
vector<int> mergeK(const vector<vector<int>>& lists) {
    using Item = tuple<int, size_t, size_t>;     // value, which list, index in it
    priority_queue<Item, vector<Item>, greater<>> heap;   // greater<> makes it a min-heap
    for (size_t i = 0; i < lists.size(); ++i)
        if (!lists[i].empty()) heap.push({lists[i][0], i, 0});
    vector<int> out;
    while (!heap.empty()) {
        auto [value, i, j] = heap.top();
        heap.pop();
        out.push_back(value);
        if (j + 1 < lists[i].size()) heap.push({lists[i][j + 1], i, j + 1});
    }
    return out;
}
//@stub
vector<int> mergeK(const vector<vector<int>>& lists) { throw logic_error("todo"); }
//@end

int main() {
    CHECK((mergeK({{1, 4, 5}, {1, 3, 4}, {2, 6}}) == vector<int>{1, 1, 2, 3, 4, 4, 5, 6}));
    CHECK((mergeK({{}, {0}, {}}) == vector<int>{0}));
    CHECK(mergeK({}).empty());
    CHECK((mergeK({{-3, -1}, {-2}}) == vector<int>{-3, -2, -1}));
    puts("ok");
}
