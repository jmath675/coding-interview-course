#include <bits/stdc++.h>
#include "check.h"
using namespace std;

class Store {
public:
    void set(int ts, const string& key, const string& field, const string& value,
             optional<int> ttl = nullopt) { throw logic_error("todo"); }
    bool del(int ts, const string& key, const string& field) { throw logic_error("todo"); }
    optional<string> get(const string& key, const string& field, int at) const { throw logic_error("todo"); }
    vector<string> scan(const string& key, const string& prefix, int at) const { throw logic_error("todo"); }
};

int main() {
    using V = vector<string>;
    Store s;
    // level 1
    s.set(1, "u1", "name", "ada");
    CHECK(s.get("u1", "name", 1) == "ada");
    CHECK(!s.get("u1", "nope", 1));
    CHECK(!s.get("nope", "name", 1));
    // level 2
    s.set(2, "u1", "nick", "al"); s.set(3, "u1", "age", "36");
    CHECK((s.scan("u1", "n", 3) == V{"name=ada", "nick=al"}));
    CHECK((s.scan("u1", "", 3) == V{"age=36", "name=ada", "nick=al"}));
    // level 3
    s.set(10, "u1", "token", "x", 5);
    CHECK(s.get("u1", "token", 14) == "x");
    CHECK(!s.get("u1", "token", 15));
    CHECK(!s.del(16, "u1", "token"));
    CHECK(s.del(20, "u1", "name"));
    CHECK((s.scan("u1", "n", 21) == V{"nick=al"}));
    // level 4
    s.set(30, "u1", "name", "grace");
    CHECK(s.get("u1", "name", 19) == "ada");
    CHECK(!s.get("u1", "name", 25));
    CHECK(s.get("u1", "name", 30) == "grace");
    CHECK(!s.get("u1", "name", 0));
    puts("ok");
}
