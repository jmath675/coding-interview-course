#include <bits/stdc++.h>
#include "check.h"
using namespace std;

struct Sample { int ts; vector<string> stack; };
struct Event { string kind; int ts; string name; bool operator==(const Event&) const = default; };

vector<Event> toEvents(const vector<Sample>& samples) { throw logic_error("todo"); }

int main() {
    using E = vector<Event>;
    CHECK((toEvents({{1, {"main"}}, {2, {"main", "f", "g"}}, {3, {"main", "h"}}, {4, {}}}) == E{
        {"start", 1, "main"}, {"start", 2, "f"}, {"start", 2, "g"},
        {"end", 3, "g"}, {"end", 3, "f"}, {"start", 3, "h"},
        {"end", 4, "h"}, {"end", 4, "main"}}));
    // recursion: the same name at different depths is a different call
    CHECK((toEvents({{1, {"f"}}, {2, {"f", "f"}}, {3, {"f"}}}) == E{
        {"start", 1, "f"}, {"start", 2, "f"}, {"end", 3, "f"}}));
    CHECK(toEvents({}).empty());
    puts("ok");
}
