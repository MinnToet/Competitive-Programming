/*
  Aho–Corasick automaton
  ----------------------
  Mục tiêu:
    - Tìm nhiều pattern (p1, p2, ..., pk) trong 1 text lớn trong O(len_text + sum_len_patterns + matches).
  Ý tưởng:
    - Xây trie chứa tất cả pattern.
    - Tạo failure links (nối về node biểu diễn prefix dài nhất có thể khi mismatch).
    - Duyệt text 1 lần; tại mỗi ký tự, đi theo chuyển tiếp (nếu không có -> theo failure), mọi pattern kết thúc ở node hiện tại (và theo các output links) đều được báo.
  Ứng dụng: phát hiện virus/mẫu, lọc từ khóa, nhiều pattern search.
  Độ phức tạp: O(sum_len_patterns + len_text + output)
*/

#include <bits/stdc++.h>
using namespace std;

struct AhoCorasick {
    struct Node {
        array<int,26> next;
        int link;        // failure link
        vector<int> out; // list of pattern ids ending here
        Node() {
            next.fill(-1);
            link = -1;
        }
    };
    vector<Node> trie;
    AhoCorasick() { trie.emplace_back(); }

    void insert(const string &s, int id) {
        int cur = 0;
        for (char ch : s) {
            int c = ch - 'a';
            if (trie[cur].next[c] == -1) {
                trie[cur].next[c] = trie.size();
                trie.emplace_back();
            }
            cur = trie[cur].next[c];
        }
        trie[cur].out.push_back(id); // pattern id ends here
    }

    void build() {
        queue<int> q;
        trie[0].link = 0;
        // set direct children of root
        for (int c = 0; c < 26; ++c) {
            int v = trie[0].next[c];
            if (v != -1) {
                trie[v].link = 0;
                q.push(v);
            } else {
                trie[0].next[c] = 0; // optimization: direct go to root
            }
        }
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (int c = 0; c < 26; ++c) {
                int u = trie[v].next[c];
                if (u != -1) {
                    trie[u].link = trie[trie[v].link].next[c];
                    // merge outputs: patterns that end at failure link node are also matched here
                    for (int id : trie[trie[u].link].out)
                        trie[u].out.push_back(id);
                    q.push(u);
                } else {
                    trie[v].next[c] = trie[trie[v].link].next[c];
                }
            }
        }
    }

    // Search text, return vector of pairs (position_end_index, pattern_id)
    vector<pair<int,int>> search(const string &text) {
        vector<pair<int,int>> matches;
        int cur = 0;
        for (int i = 0; i < (int)text.size(); ++i) {
            int c = text[i] - 'a';
            cur = trie[cur].next[c];
            // every pattern that ends in this node is a match ending at position i
            for (int id : trie[cur].out) matches.emplace_back(i, id);
        }
        return matches;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Ví dụ: tìm nhiều pattern trong 1 text
    vector<string> patterns = {"he", "she", "his", "hers"};
    string text = "ahishers";

    AhoCorasick ac;
    for (int i = 0; i < (int)patterns.size(); ++i) ac.insert(patterns[i], i);
    ac.build();

    auto matches = ac.search(text);
    // in kết quả: vị trí kết thúc và pattern id (vị trí bắt = end - len + 1)
    for (auto [pos, id] : matches) {
        int start = pos - (int)patterns[id].size() + 1;
        cout << "pattern \"" << patterns[id] << "\" found at [" << start << "," << pos << "]\n";
    }

    // Expected matches:
    // "his" at [1,3], "she" at [3,5], "he" at [4,5], "hers" at [4,7]
    return 0;
}
