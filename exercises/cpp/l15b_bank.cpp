#include <bits/stdc++.h>
#include "check.h"
using namespace std;

vector<string> bank(const vector<string>& commands) {
    throw logic_error("todo");
}

int main() {
    CHECK((bank(vector<string>{"1 DEPOSIT a 1000", "2 PAY a 500", "101 DEPOSIT a 0", "102 DEPOSIT a 0"}) == vector<string>{"1000", "500", "500", "510"}));
    CHECK((bank(vector<string>{"1 DEPOSIT a 100", "2 DEPOSIT b 50", "3 MOVE a b 30", "4 PAY b 80", "5 TOP 5"}) == vector<string>{"100", "50", "70", "0", "b(80),a(30)"}));
    CHECK((bank(vector<string>{"1 PAY x 5", "2 DEPOSIT a 10", "3 PAY a 11", "4 MOVE a a 1", "5 MOVE a z 1", "6 TOP 1"}) == vector<string>{"fail", "10", "fail", "fail", "fail", "a(0)"}));
    CHECK((bank(vector<string>{"1 DEPOSIT b 9", "1 DEPOSIT a 9", "2 TOP 2"}) == vector<string>{"9", "9", "a(0),b(0)"}));
    CHECK((bank(vector<string>{}) == vector<string>{}));
    puts("ok");
}
