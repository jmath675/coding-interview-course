#include <bits/stdc++.h>
#include "check.h"
using namespace std;

//@solution
int minRooms(const vector<pair<int, int>>& meetings) {
    vector<pair<int, int>> events;               // (time, +1 or -1)
    for (auto [start, end] : meetings) {
        events.push_back({start, 1});
        events.push_back({end, -1});
    }
    sort(events.begin(), events.end());          // at equal times -1 sorts first
    int rooms = 0, best = 0;
    for (auto [time, delta] : events) {
        rooms += delta;
        best = max(best, rooms);
    }
    return best;
}
//@stub
int minRooms(const vector<pair<int, int>>& meetings) { throw logic_error("todo"); }
//@end

int main() {
    CHECK(minRooms({{0, 30}, {5, 10}, {15, 20}}) == 2);
    CHECK(minRooms({{7, 10}, {2, 4}}) == 1);
    CHECK(minRooms({{1, 5}, {5, 9}}) == 1);
    CHECK(minRooms({{1, 4}, {2, 5}, {3, 6}}) == 3);
    CHECK(minRooms({}) == 0);
    puts("ok");
}
