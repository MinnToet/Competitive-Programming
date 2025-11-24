/*
  sparse_table_rmq.cpp
  Mô tả:
    - Sparse Table: tiền xử lý O(n log n), trả lời truy vấn min/max trên đoạn O(1).
    - Chỉ hỗ trợ các hàm giao hoán (idempotent) như min, max, gcd.
  Ứng dụng:
    - RMQ (Range Minimum Query), LCA (kết hợp với Euler Tour).
  Input:
    n q
    a1 ... an
    q dòng: l r  (1-based)
*/
#include <bits/stdc++.h>
using namespace std;

struct SparseTable {
    int n, LOG;
    vector<vector<long long>> st;
    vector<int> lg;
    SparseTable(const vector<long long>& a) {
        n = a.size();
        LOG = 32 - __builtin_clz(n);
        st.assign(LOG, vector<long long>(n));
        st[0] = a;
        for (int k = 1; k < LOG; ++k)
            for (int i = 0; i + (1<<k) <= n; ++i)
                st[k][i] = min(st[k-1][i], st[k-1][i + (1<<(k-1))]);
        lg.assign(n+1,0);
        for (int i=2;i<=n;i++) lg[i]=lg[i/2]+1;
    }
    long long query(int l, int r) { // 0-based inclusive
        int k = lg[r-l+1];
        return min(st[k][l], st[k][r - (1<<k) + 1]);
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,q; if (!(cin >> n >> q)) return 0;
    vector<long long> a(n);
    for (int i=0;i<n;i++) cin >> a[i];
    SparseTable st(a);
    while (q--){
        int l,r; cin >> l >> r; l--; r--;
        cout << st.query(l,r) << '\n';
    }
    return 0;
}
