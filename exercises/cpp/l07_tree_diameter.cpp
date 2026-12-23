#include <bits/stdc++.h>
#include "check.h"
using namespace std;

struct Tree {
    unique_ptr<Tree> left, right;
};

int diameter(const Tree* root) { throw logic_error("todo"); }

using P = unique_ptr<Tree>;
P T(P l = nullptr, P r = nullptr) { return P(new Tree{std::move(l), std::move(r)}); }

int main() {
    CHECK(diameter(nullptr) == 0);
    CHECK(diameter(T().get()) == 0);
    CHECK(diameter(T(T(T(), T()), T()).get()) == 3);
    // the longest path does not pass through the root
    CHECK(diameter(T(T(T(T(T())), T(nullptr, T(nullptr, T())))).get()) == 6);
    puts("ok");
}
