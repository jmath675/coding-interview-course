#include <bits/stdc++.h>
#include "check.h"
using namespace std;

using State = pair<size_t, size_t>;

//@solution
class ListsIterator {
    const vector<vector<int>>& lists;            // borrowed, must outlive the iterator
    size_t i = 0, j = 0;                         // the next item to look at

public:
    explicit ListsIterator(const vector<vector<int>>& l) : lists(l) {}

    optional<int> next() {
        while (i < lists.size() && j >= lists[i].size()) ++i, j = 0;  // skip finished lists
        if (i == lists.size()) return nullopt;
        return lists[i][j++];
    }

    State state() const { return {i, j}; }
    void restore(State s) { tie(i, j) = s; }
};
//@stub
class ListsIterator {
public:
    explicit ListsIterator(const vector<vector<int>>& l) {}
    optional<int> next() { throw logic_error("todo"); }
    State state() const { throw logic_error("todo"); }
    void restore(State s) { throw logic_error("todo"); }
};
//@end

int main() {
    vector<vector<int>> data{{}, {1, 2}, {}, {}, {3}, {}};
    vector<optional<int>> full{1, 2, 3, nullopt, nullopt};
    // resume from every possible point and compare with an uninterrupted run
    for (size_t stop = 0; stop <= full.size(); ++stop) {
        ListsIterator it(data);
        vector<optional<int>> got;
        for (size_t n = 0; n < stop; ++n) got.push_back(it.next());
        State saved = it.state();
        it.next();                               // moving on must not change the saved state
        ListsIterator fresh(data);
        fresh.restore(saved);
        for (size_t n = stop; n < full.size(); ++n) got.push_back(fresh.next());
        CHECK(got == full);
    }
    vector<vector<int>> none;
    CHECK(!ListsIterator(none).next());
    puts("ok");
}
