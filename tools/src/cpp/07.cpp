#include <bits/stdc++.h>
#include "check.h"
using namespace std;

struct Tree {
    unique_ptr<Tree> left, right;
};

//@solution
int height(const Tree* node, int& best) {
    if (!node) return 0;
    int l = height(node->left.get(), best);
    int r = height(node->right.get(), best);
    best = max(best, l + r);                     // path that bends at this node
    return 1 + max(l, r);                        // path the parent can extend
}

int diameter(const Tree* root) {
    int best = 0;
    height(root, best);
    return best;
}
//@stub
int diameter(const Tree* root) { throw logic_error("todo"); }
//@end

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
