#include <bits/stdc++.h>
using namespace std;

struct Trie {
    struct Node {
        int cnt;
        Node* child[26];
        Node() { cnt = 0; fill(begin(child), end(child), nullptr); }
    };
    Node* root;
    Trie() { root = new Node(); }

    void insert(const string& s) {
        Node* cur = root;
        for (char c : s) {
            int id = c - 'a';
            if (!cur->child[id]) cur->child[id] = new Node();
            cur = cur->child[id];
            cur->cnt++;
        }
    }

    int prefix_count(const string& p) {
        Node* cur = root;
        for (char c : p) {
            int id = c - 'a';
            if (!cur->child[id]) return 0;
            cur = cur->child[id];
        }
        return cur->cnt;
    }
};

int main() {
    Trie trie;
    trie.insert("apple");
    trie.insert("app");
    cout << trie.prefix_count("app") << "\n"; // 2
}
