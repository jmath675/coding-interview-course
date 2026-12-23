#include <bits/stdc++.h>
#include "check.h"
using namespace std;

class LRUCache {
public:
    explicit LRUCache(size_t capacity) {}
    optional<int> get(int key) { throw logic_error("todo"); }
    void put(int key, int val) { throw logic_error("todo"); }
};

int main() {
    LRUCache c(2);
    c.put(1, 1); c.put(2, 2);
    CHECK(c.get(1) == 1);
    c.put(3, 3);
    CHECK(!c.get(2));
    c.put(1, 10); c.put(4, 4);
    CHECK(!c.get(3));
    CHECK(c.get(1) == 10);
    CHECK(c.get(4) == 4);
    LRUCache one(1);
    one.put(1, 1); one.put(2, 2);
    CHECK(!one.get(1));
    CHECK(one.get(2) == 2);
    puts("ok");
}
