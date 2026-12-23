#include <bits/stdc++.h>
#include "check.h"
using namespace std;

long long kthProduct(long long rows, long long cols, long long k) {
    throw logic_error("todo");
}

int main() {
    CHECK((kthProduct(3, 3, 5) == 3));
    CHECK((kthProduct(2, 3, 6) == 6));
    CHECK((kthProduct(1, 1, 1) == 1));
    CHECK((kthProduct(4, 5, 10) == 6));
    CHECK((kthProduct(30000, 30000, 900000000) == 900000000));
    puts("ok");
}
