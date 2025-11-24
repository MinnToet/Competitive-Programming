/*
  Suffix Array (doubling) + LCP (Kasai)
  -------------------------------------
  Mục tiêu:
    - Xây suffix array SA: các chỉ số bắt đầu suffix theo thứ tự từ điển.
    - LCP[i] = length of longest common prefix between suffix SA[i] and SA[i-1].
  Ý tưởng (doubling):
    - Ban đầu sort theo ký tự (k=0).
    - Với mỗi bước k -> sort theo cặp (rank[i], rank[i+2^k]).
    - Dùng stable sort / counting / radix trên cặp để đạt O(n log n).
  Kasai để tính LCP trong O(n) từ SA.
  Ứng dụng: tìm substring lặp, tìm số lượng substring khác nhau, pattern matching (with binary search).
  Độ phức tạp: O(n log n) cho SA, O(n) cho LCP.
*/

#include <bits/stdc++.h>
using namespace std;

vector<int> buildSA(const string &s) {
    int n = s.size();
    int alphabet = 256;
    vector<int> sa(n), r(n), tmp(n);
    // initial ranking by characters
    for (int i = 0; i < n; ++i) r[i] = (unsigned char)s[i];
    iota(sa.begin(), sa.end(), 0);

    for (int k = 1; ; k <<= 1) {
        auto cmp = [&](int i, int j) {
            if (r[i] != r[j]) return r[i] < r[j];
            int ri = i + k < n ? r[i + k] : -1;
            int rj = j + k < n ? r[j + k] : -1;
            return ri < rj;
        };
        sort(sa.begin(), sa.end(), cmp);
        tmp[sa[0]] = 0;
        for (int i = 1; i < n; ++i)
            tmp[sa[i]] = tmp[sa[i-1]] + (cmp(sa[i-1], sa[i]) ? 1 : 0);
        r = tmp;
        if (r[sa[n-1]] == n-1) break; // all ranks distinct
    }
    return sa;
}

// Kasai LCP: given string s and SA, compute lcp array (lcp[0]=0)
vector<int> buildLCP(const string &s, const vector<int> &sa) {
    int n = s.size();
    vector<int> rank(n), lcp(n);
    for (int i = 0; i < n; ++i) rank[sa[i]] = i;
    int h = 0;
    for (int i = 0; i < n; ++i) {
        if (rank[i] > 0) {
            int j = sa[rank[i] - 1];
            while (i + h < n && j + h < n && s[i + h] == s[j + h]) ++h;
            lcp[rank[i]] = h;
            if (h > 0) --h;
        } else {
            lcp[rank[i]] = 0;
        }
    }
    return lcp;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s = "banana";
    // It's common to append sentinel '$' smaller than any char, but SA algorithm above handles without it.
    auto sa = buildSA(s);
    auto lcp = buildLCP(s, sa);

    cout << "SA:\n";
    for (int idx : sa) cout << idx << ' ';
    cout << "\nLCP:\n";
    for (int v : lcp) cout << v << ' ';
    cout << "\n";

    // Example usage: number of distinct substrings = n*(n+1)/2 - sum(LCP)
    long long n = s.size();
    long long total = n * (n + 1) / 2;
    long long sumlcp = 0;
    for (int i = 0; i < (int)lcp.size(); ++i) sumlcp += lcp[i];
    cout << "Distinct substrings = " << (total - sumlcp) << "\n"; // for "banana" = 15
    return 0;
}
