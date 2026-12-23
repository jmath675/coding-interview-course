#include <bits/stdc++.h>
#include "check.h"
using namespace std;

vector<string> steadyEvents(const vector<string>& samples, long long n) {
    vector<string> events, prev;
    vector<long long> seen;                        // samples in a row, one per open frame
    for (auto& line : samples) {
        istringstream in(line);
        string ts, name;
        in >> ts;
        vector<string> stack;
        while (in >> name) stack.push_back(name);
        size_t same = 0;
        while (same < min(prev.size(), stack.size()) && prev[same] == stack[same]) ++same;
        for (size_t i = prev.size(); i-- > same;)
            if (seen[i] >= n) events.push_back("end " + ts + " " + prev[i]);
        seen.resize(same);
        seen.resize(stack.size(), 0);
        for (size_t i = 0; i < stack.size(); ++i)
            if (++seen[i] == n) events.push_back("start " + ts + " " + stack[i]);
        prev = stack;
    }
    return events;
}

int main() {
    CHECK((steadyEvents(vector<string>{"1 main", "2 main f", "3 main f g", "4 main"}, 2) == vector<string>{"start 2 main", "start 3 f", "end 4 f"}));
    CHECK((steadyEvents(vector<string>{"1 main", "2 main f", "3 main h", "4"}, 1) == vector<string>{"start 1 main", "start 2 f", "end 3 f", "start 3 h", "end 4 h", "end 4 main"}));
    CHECK((steadyEvents(vector<string>{"1 f", "2 f f", "3 f f"}, 2) == vector<string>{"start 2 f", "start 3 f"}));
    CHECK((steadyEvents(vector<string>{"1 a", "2 b", "3 a"}, 2) == vector<string>{}));
    CHECK((steadyEvents(vector<string>{}, 3) == vector<string>{}));
    puts("ok");
}
