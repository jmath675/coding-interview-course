#include <bits/stdc++.h>
#include "check.h"
using namespace std;

//@solution
class LRUCache {
    size_t cap;
    list<pair<int, int>> order;                  // front is the most recently used
    unordered_map<int, list<pair<int, int>>::iterator> where;

public:
    explicit LRUCache(size_t capacity) : cap(capacity) {}

    optional<int> get(int key) {
        auto it = where.find(key);
        if (it == where.end()) return nullopt;
        order.splice(order.begin(), order, it->second);  // O(1), iterators stay valid
        return it->second->second;
    }

    void put(int key, int val) {
        if (cap == 0) return;
        if (auto it = where.find(key); it != where.end()) {
            it->second->second = val;
            order.splice(order.begin(), order, it->second);
            return;
        }
        if (order.size() == cap) {
            where.erase(order.back().first);     // erase from the map first
            order.pop_back();
        }
        order.emplace_front(key, val);
        where[key] = order.begin();
    }
};
//@stub
class LRUCache {
public:
    explicit LRUCache(size_t capacity) {}
    optional<int> get(int key) { throw logic_error("todo"); }
    void put(int key, int val) { throw logic_error("todo"); }
};
//@end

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
