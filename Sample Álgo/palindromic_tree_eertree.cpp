/*
  Palindromic Tree (Eertree)
  --------------------------
  Mục tiêu:
    - Lưu tất cả palindrome substring riêng biệt của một chuỗi, tạo nhanh các nút tương ứng.
  Ý tưởng:
    - Mỗi node đại diện 1 palindrome (chuỗi đối xứng). Có 2 root: độ dài -1 và 0.
    - Khi thêm ký tự mới ở cuối, tìm largest palindromic suffix của tiền tố hiện tại sao cho có thể mở rộng.
    - Tạo node mới nếu palindrome mới xuất hiện.
  Ứng dụng:
    - Đếm palindrome khác nhau, đếm tổng palindrome, tìm longest palindromic substring, ...
  Độ phức tạp: O(n * sigma) (thực tế O(n)).
*/

#include <bits/stdc++.h>
using namespace std;

struct Eertree {
    struct Node {
        int next[26];
        int len; // length of palindrome
        int sufflink; // suffix link to next smaller palindrome
        int occ; // number of occurrences as palindromic suffix (to propagate later)
        Node(int l=0) { len = l; sufflink = 0; occ = 0; fill(begin(next), end(next), -1); }
    };
    vector<Node> tree;
    string s; // built string
    int suff; // max suffix-palindrome node index

    Eertree() {
        tree.clear();
        tree.emplace_back(-1); // node 0: len = -1
        tree.emplace_back(0);  // node 1: len = 0
        tree[0].sufflink = 0;
        tree[1].sufflink = 0;
        suff = 1; // empty string suffix
        s = "";
    }

    void add_char(char ch) {
        int c = ch - 'a';
        s.push_back(ch);
        int pos = s.size() - 1;
        int cur = suff;
        // find largest palindrome we can extend
        while (true) {
            int curlen = tree[cur].len;
            if (pos - 1 - curlen >= 0 && s[pos - 1 - curlen] == ch) break;
            cur = tree[cur].sufflink;
        }
        if (tree[cur].next[c] != -1) {
            suff = tree[cur].next[c];
            tree[suff].occ++; // existing palindrome occurs again
            return;
        }
        // create new node
        Node node(tree[cur].len + 2);
        tree.push_back(node);
        int newNode = tree.size() - 1;
        tree[cur].next[c] = newNode;
        if (tree[newNode].len == 1) {
            tree[newNode].sufflink = 1; // link to empty palindrome
            tree[newNode].occ = 1;
            suff = newNode;
            return;
        }
        // find suffix link for newNode
        while (true) {
            cur = tree[cur].sufflink;
            int curlen = tree[cur].len;
            if (pos - 1 - curlen >= 0 && s[pos - 1 - curlen] == ch) {
                tree[newNode].sufflink = tree[cur].next[c];
                break;
            }
        }
        tree[newNode].occ = 1;
        suff = newNode;
    }

    // After insertion, propagate occurrences from longer to shorter palindromes
    void propagate_occurrences() {
        // nodes are created in increasing len order except nodes 0 and 1; we can sort by len
        vector<int> order(tree.size());
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b){ return tree[a].len > tree[b].len; });
        for (int v : order) {
            if (v <= 1) continue;
            tree[tree[v].sufflink].occ += tree[v].occ;
        }
    }

    int distinct_palindromes() const {
        return (int)tree.size() - 2; // exclude 2 roots
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s = "ababa";
    Eertree ert;
    for (char c : s) ert.add_char(c);
    ert.propagate_occurrences();

    cout << "Distinct palindromic substrings = " << ert.distinct_palindromes() << "\n";
    // We can also list occurrences per palindrome node if desired.
    return 0;
}
