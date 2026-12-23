#include <bits/stdc++.h>
#include "check.h"
using namespace std;

struct Sample { int ts; vector<string> stack; };
struct Event { string kind; int ts; string name; bool operator==(const Event&) const = default; };

//@solution
vector<Event> toEvents(const vector<Sample>& samples) {
    vector<Event> events;
    vector<string> prev;
    for (const auto& [ts, stack] : samples) {
        size_t same = 0;
        while (same < min(prev.size(), stack.size()) && prev[same] == stack[same]) ++same;
        for (size_t i = prev.size(); i-- > same;)
            events.push_back({"end", ts, prev[i]});      // innermost ends first
        for (size_t i = same; i < stack.size(); ++i)
            events.push_back({"start", ts, stack[i]});   // outermost starts first
        prev = stack;
    }
    return events;
}
//@stub
vector<Event> toEvents(const vector<Sample>& samples) { throw logic_error("todo"); }
//@end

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
