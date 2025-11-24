/*
  Suffix Automaton (SAM)
  ----------------------
  Mục tiêu:
    - Xây cấu trúc trạng thái đúng đắn biểu diễn mọi substring của 1 string s.
    - Cho phép đếm số lượng substring khác nhau, tìm occurrence, tìm longest common substring giữa 2 chuỗi, ...
  Ý tưởng:
    - SAM là DAG các trạng thái; mỗi trạng thái đại diện cho tập các end positions của một tập substring.
    - Khi thêm ký tự c: tạo state cur, xử lý link/clone nếu cần.
  Độ phức tạp: O(n * sigma) xây dựng (thực tế O(n)).
*/

#include <bits/stdc++.h>
using namespace std;

struct SAM {
    struct State {
        int len, link;
        array<int,26> next;
        long long occ; // số lượng endpos (dùng để đếm occurrences nếu cần)
        State() {
            len = 0; link = -1; occ = 0;
            next.fill(-1);
        }
    };
    vector<State> st;
    int last; // state tương ứng suffix toàn bộ chuỗi đã xử lý

    SAM() { st.emplace_back(); last = 0; }

    void extend(char ch) {
        int c = ch - 'a';
        int cur = st.size(); st.emplace_back();
        st[cur].len = st[last].len + 1;
        st[cur].occ = 1; // mỗi state thêm lần đầu là 1 endpos (sau propagate sẽ có tổng)
        int p = last;
        while (p != -1 && st[p].next[c] == -1) {
            st[p].next[c] = cur;
            p = st[p].link;
        }
        if (p == -1) {
            st[cur].link = 0;
        } else {
            int q = st[p].next[c];
            if (st[p].len + 1 == st[q].len) {
                st[cur].link = q;
            } else {
                // clone q
                int clone = st.size(); st.emplace_back();
                st[clone] = st[q];
                st[clone].len = st[p].len + 1;
                st[clone].occ = 0; // clone doesn't represent new endpos directly
                while (p != -1 && st[p].next[c] == q) {
                    st[p].next[c] = clone;
                    p = st[p].link;
                }
                st[q].link = st[cur].link = clone;
            }
        }
        last = cur;
    }

    // After building, propagate occurrences by topological order of len descending
    void propagate_occurrences() {
        int maxlen = 0;
        for (auto &s : st) maxlen = max(maxlen, s.len);
        vector<int> cnt(maxlen + 1, 0);
        for (auto &s : st) cnt[s.len]++;
        for (int i = 1; i <= maxlen; ++i) cnt[i] += cnt[i-1];
        vector<int> order(st.size());
        for (int i = st.size() - 1; i >= 0; --i) order[--cnt[st[i].len]] = i;
        // order is increasing by len; we want decreasing to propagate to links
        for (int i = (int)order.size() - 1; i > 0; --i) {
            int v = order[i];
            if (st[v].link != -1) st[st[v].link].occ += st[v].occ;
        }
    }

    // Number of distinct substrings = sum(len[v] - len[link[v]]) over all states (except root)
    long long count_distinct_substrings() {
        long long ans = 0;
        for (int v = 1; v < (int)st.size(); ++v)
            ans += (st[v].len - st[st[v].link].len);
        return ans;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s = "ababa";
    SAM sam;
    for (char c : s) sam.extend(c);
    sam.propagate_occurrences();

    cout << "states = " << sam.st.size() << "\n";
    cout << "distinct substrings = " << sam.count_distinct_substrings() << "\n";
    // occ of a substring can be queried by walking automaton: state.occ gives number of endpos of all substrings represented by that state.

    // Example: to check occurrences of "aba", walk from root
    string pat = "aba";
    int cur = 0;
    bool ok = true;
    for (char c : pat) {
        int d = c - 'a';
        if (sam.st[cur].next[d] == -1) { ok = false; break; }
        cur = sam.st[cur].next[d];
    }
    if (ok) cout << "occurrences of \"" << pat << "\" = " << sam.st[cur].occ << "\n";
    else cout << "\"" << pat << "\" not found\n";

    return 0;
}
