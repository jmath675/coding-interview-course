#include <bits/stdc++.h>
#include "check.h"
using namespace std;

//@solution
struct Trie {
    array<unique_ptr<Trie>, 26> next;
    const string* word = nullptr;                // set where a full word ends
};

vector<string> findWords(vector<string> board, const vector<string>& words) {
    Trie root;
    for (auto& w : words) {
        Trie* node = &root;
        for (char ch : w) {
            auto& child = node->next[ch - 'a'];
            if (!child) child = make_unique<Trie>();
            node = child.get();
        }
        node->word = &w;
    }
    int rows = board.size(), cols = rows ? board[0].size() : 0;
    vector<string> found;
    function<void(int, int, Trie*)> walk = [&](int r, int c, Trie* parent) {
        if (r < 0 || r >= rows || c < 0 || c >= cols || board[r][c] == '#') return;
        char ch = board[r][c];
        Trie* node = parent->next[ch - 'a'].get();
        if (!node) return;
        if (node->word) {
            found.push_back(*node->word);
            node->word = nullptr;                // report each word once
        }
        board[r][c] = '#';                       // choose
        walk(r + 1, c, node); walk(r - 1, c, node);
        walk(r, c + 1, node); walk(r, c - 1, node);
        board[r][c] = ch;                        // un-choose
    };
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c) walk(r, c, &root);
    sort(found.begin(), found.end());
    return found;
}
//@stub
vector<string> findWords(vector<string> board, const vector<string>& words) { throw logic_error("todo"); }
//@end

int main() {
    using V = vector<string>;
    CHECK((findWords({"oaan", "etae", "ihkr", "iflv"}, {"oath", "pea", "eat", "rain"}) == V{"eat", "oath"}));
    CHECK(findWords({"ab", "cd"}, {"abcb"}).empty());
    CHECK((findWords({"aa"}, {"a", "aa", "aaa"}) == V{"a", "aa"}));
    CHECK(findWords(V{}, V{"a"}).empty());
    puts("ok");
}
