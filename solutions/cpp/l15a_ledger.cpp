#include <bits/stdc++.h>
#include "check.h"
using namespace std;

vector<string> ledger(const vector<string>& commands) {
    unordered_map<string, long long> balance;
    vector<string> out;
    for (auto& line : commands) {
        istringstream in(line);
        string op, name;
        in >> op >> name;
        auto it = balance.find(name);
        if (op == "OPEN") {
            out.push_back(it == balance.end() ? "ok" : "exists");
            balance.emplace(name, 0);
        } else if (it == balance.end()) {
            out.push_back("missing");
        } else {
            long long amount = 0;
            if (op == "DEPOSIT") in >> amount;
            it->second += amount;
            out.push_back(to_string(it->second));
        }
    }
    return out;
}

int main() {
    CHECK((ledger(vector<string>{"OPEN a", "DEPOSIT a 50", "DEPOSIT a 25", "BALANCE a"}) == vector<string>{"ok", "50", "75", "75"}));
    CHECK((ledger(vector<string>{"BALANCE a", "OPEN a", "OPEN a"}) == vector<string>{"missing", "ok", "exists"}));
    CHECK((ledger(vector<string>{"DEPOSIT z 5"}) == vector<string>{"missing"}));
    CHECK((ledger(vector<string>{}) == vector<string>{}));
    CHECK((ledger(vector<string>{"OPEN a", "OPEN b", "DEPOSIT b 7", "BALANCE a"}) == vector<string>{"ok", "ok", "7", "0"}));
    puts("ok");
}
