#include <bits/stdc++.h>
#include "check.h"
using namespace std;

vector<string> bank(const vector<string>& commands) {
    struct Account { long long balance = 0, sent = 0; };
    struct Cashback { long long due; string name; long long amount; };
    map<string, Account> accounts;                 // sorted, so ties in TOP are easy
    queue<Cashback> pending;

    auto withdraw = [&](const string& name, long long amount) {
        auto it = accounts.find(name);
        if (it == accounts.end() || it->second.balance < amount) return false;
        it->second.balance -= amount;
        it->second.sent += amount;
        return true;
    };
    auto top = [&](size_t n) {
        vector<pair<long long, string>> ranked;
        for (auto& [name, a] : accounts) ranked.push_back({-a.sent, name});
        sort(ranked.begin(), ranked.end());
        string text;
        for (size_t i = 0; i < min(n, ranked.size()); ++i)
            text += (i ? "," : "") + ranked[i].second + "(" + to_string(-ranked[i].first) + ")";
        return text;
    };

    vector<string> out;
    for (auto& line : commands) {
        istringstream in(line);
        long long now, amount;
        string op, name, to;
        in >> now >> op;
        while (!pending.empty() && pending.front().due <= now) {
            accounts[pending.front().name].balance += pending.front().amount;
            pending.pop();
        }
        bool ok = true;
        if (op == "TOP") {
            in >> amount;
            out.push_back(top(amount));
            continue;
        }
        in >> name;
        if (op == "DEPOSIT") {
            in >> amount;
            accounts[name].balance += amount;
        } else if (op == "PAY") {
            in >> amount;
            ok = withdraw(name, amount);
            if (ok) pending.push({now + 100, name, amount * 2 / 100});
        } else {
            in >> to >> amount;
            ok = to != name && accounts.count(to) && withdraw(name, amount);
            if (ok) accounts[to].balance += amount;
        }
        out.push_back(ok ? to_string(accounts[name].balance) : "fail");
    }
    return out;
}

int main() {
    CHECK((bank(vector<string>{"1 DEPOSIT a 1000", "2 PAY a 500", "101 DEPOSIT a 0", "102 DEPOSIT a 0"}) == vector<string>{"1000", "500", "500", "510"}));
    CHECK((bank(vector<string>{"1 DEPOSIT a 100", "2 DEPOSIT b 50", "3 MOVE a b 30", "4 PAY b 80", "5 TOP 5"}) == vector<string>{"100", "50", "70", "0", "b(80),a(30)"}));
    CHECK((bank(vector<string>{"1 PAY x 5", "2 DEPOSIT a 10", "3 PAY a 11", "4 MOVE a a 1", "5 MOVE a z 1", "6 TOP 1"}) == vector<string>{"fail", "10", "fail", "fail", "fail", "a(0)"}));
    CHECK((bank(vector<string>{"1 DEPOSIT b 9", "1 DEPOSIT a 9", "2 TOP 2"}) == vector<string>{"9", "9", "a(0),b(0)"}));
    CHECK((bank(vector<string>{}) == vector<string>{}));
    puts("ok");
}
