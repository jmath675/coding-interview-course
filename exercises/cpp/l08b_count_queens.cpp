#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long countQueens(long long n) {
    throw logic_error("todo");
}

int main() {
    CHECK((countQueens(4) == 2));
    CHECK((countQueens(1) == 1));
    CHECK((countQueens(2) == 0));
    CHECK((countQueens(6) == 4));
    CHECK((countQueens(8) == 92));
    puts("ok");
}
