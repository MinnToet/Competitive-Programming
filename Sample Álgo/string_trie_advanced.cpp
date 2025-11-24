#include <bits/stdc++.h>
using namespace std;

/*
🌲 Trie nâng cao
----------------
Hỗ trợ:
 - Thêm từ
 - Đếm số lần xuất hiện
 - Xóa từ

💡 Mẹo:
 - Duyệt từng ký tự, mỗi nút lưu số lượng xuất hiện của prefix.
*/

struct Trie {
    struct Node {
        int cntEnd, cntPrefix;
        Node* child[26];
        Node() {
            cntEnd = cntPrefix = 0;
            fill(begin(child), end(child), nullptr);
        }
    };
    Node* root;
    Trie() { root = new Node(); }

    void insert(const string& s) {
        Node* cur = root;
        for (char c : s) {
            int id = c - 'a';
            if (!cur->child[id]) cur->child[id] = new Node();
            cur = cur->child[id];
            cur->cntPrefix++;
        }
        cur->cntEnd++;
    }

    bool search(const string& s) {
        Node* cur = root;
        for (char c : s) {
            int id = c - 'a';
            if (!cur->child[id]) return false;
            cur = cur->child[id];
        }
        return cur->cntEnd > 0;
    }

    void erase(const string& s) {
        if (!search(s)) return;
        Node* cur = root;
        for (char c : s) {
            int id = c - 'a';
            cur = cur->child[id];
            cur->cntPrefix--;
        }
        cur->cntEnd--;
    }
};

int main() {
    Trie t;
    t.insert("apple");
    t.insert("app");
    cout << t.search("apple") << "\n"; // 1
    t.erase("apple");
    cout << t.search("apple") << "\n"; // 0
}
