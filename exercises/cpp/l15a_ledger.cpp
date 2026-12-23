#include <bits/stdc++.h>
#include "check.h"
using namespace std;

vector<string> ledger(const vector<string>& commands) {
    throw logic_error("todo");
}

int main() {
    CHECK((ledger(vector<string>{"OPEN a", "DEPOSIT a 50", "DEPOSIT a 25", "BALANCE a"}) == vector<string>{"ok", "50", "75", "75"}));
    CHECK((ledger(vector<string>{"BALANCE a", "OPEN a", "OPEN a"}) == vector<string>{"missing", "ok", "exists"}));
    CHECK((ledger(vector<string>{"DEPOSIT z 5"}) == vector<string>{"missing"}));
    CHECK((ledger(vector<string>{}) == vector<string>{}));
    CHECK((ledger(vector<string>{"OPEN a", "OPEN b", "DEPOSIT b 7", "BALANCE a"}) == vector<string>{"ok", "ok", "7", "0"}));
    puts("ok");
}
