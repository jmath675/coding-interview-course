#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long heaviestPath(const vector<long long>& values, const vector<long long>& left, const vector<long long>& right) {
    throw logic_error("todo");
}

int main() {
    CHECK((heaviestPath(vector<long long>{1, 2, 3}, vector<long long>{1, -1, -1}, vector<long long>{2, -1, -1}) == 6));
    CHECK((heaviestPath(vector<long long>{-10, 9, 20, 15, 7}, vector<long long>{1, -1, 3, -1, -1}, vector<long long>{2, -1, 4, -1, -1}) == 42));
    CHECK((heaviestPath(vector<long long>{-3}, vector<long long>{-1}, vector<long long>{-1}) == -3));
    CHECK((heaviestPath(vector<long long>{2, -1}, vector<long long>{1, -1}, vector<long long>{-1, -1}) == 2));
    CHECK((heaviestPath(vector<long long>{-2, -5, -1}, vector<long long>{1, -1, -1}, vector<long long>{2, -1, -1}) == -1));
    puts("ok");
}
