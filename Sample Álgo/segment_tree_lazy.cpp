/*
  segment_tree_lazy.cpp
  Mô tả:
    - Segment Tree với Lazy Propagation để cập nhật cộng trên đoạn và truy vấn tổng trên đoạn.
    - Xây dựng O(n), update/query O(log n).
  Input:
    n q
    a1 ... an
    q dòng:
      type l r v
      type=1: add v to [l,r]
      type=2: query sum [l,r]
    (l,r là 1-based)
*/
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct SegLazy {
    int n;
    vector<ll> st, lazy;
    SegLazy(int n=0): n(n) {
        st.assign(4*n+5, 0);
        lazy.assign(4*n+5, 0);
    }
    void build(int p, int l, int r, const vector<ll>& a) {
        if (l == r) { st[p] = a[l]; return; }
        int m = (l+r)>>1;
        build(p<<1,l,m,a);
        build(p<<1|1,m+1,r,a);
        st[p] = st[p<<1] + st[p<<1|1];
    }
    void push(int p, int l, int r) {
        if (lazy[p] != 0) {
            st[p] += lazy[p] * (r - l + 1);
            if (l != r) {
                lazy[p<<1] += lazy[p];
                lazy[p<<1|1] += lazy[p];
            }
            lazy[p] = 0;
        }
    }
    void update(int p, int l, int r, int i, int j, ll val) {
        push(p,l,r);
        if (r < i || l > j) return;
        if (l >= i && r <= j) {
            lazy[p] += val;
            push(p,l,r);
            return;
        }
        int m = (l+r)>>1;
        update(p<<1, l, m, i, j, val);
        update(p<<1|1, m+1, r, i, j, val);
        st[p] = st[p<<1] + st[p<<1|1];
    }
    ll query(int p, int l, int r, int i, int j) {
        push(p,l,r);
        if (r < i || l > j) return 0;
        if (l >= i && r <= j) return st[p];
        int m = (l+r)>>1;
        return query(p<<1,l,m,i,j) + query(p<<1|1,m+1,r,i,j);
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,q; if (!(cin >> n >> q)) return 0;
    vector<long long> a(n+1);
    for (int i=1;i<=n;i++) cin >> a[i];
    SegLazy seg(n);
    seg.build(1,1,n,a);
    while (q--){
        int type,l,r; cin >> type >> l >> r;
        if (type == 1) {
            long long v; cin >> v;
            seg.update(1,1,n,l,r,v);
        } else {
            cout << seg.query(1,1,n,l,r) << '\n';
        }
    }
    return 0;
}
