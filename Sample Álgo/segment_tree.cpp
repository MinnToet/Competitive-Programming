// segment_tree.cpp
#include <bits/stdc++.h>
using namespace std;

// 🧩 Giải thích:
// Segment Tree cho phép:
// - Cập nhật phần tử O(log n)
// - Truy vấn tổng / min / max trên đoạn O(log n)
// Ứng dụng: bài toán range query.

struct SegmentTree {
    int n; vector<long long> st;
    SegmentTree(int n): n(n), st(4 * n, 0) {}
    void update(int id, int l, int r, int pos, long long val) {
        if (l == r) { st[id] = val; return; }
        int mid = (l + r) / 2;
        if (pos <= mid) update(id*2, l, mid, pos, val);
        else update(id*2+1, mid+1, r, pos, val);
        st[id] = st[id*2] + st[id*2+1];
    }
    long long query(int id, int l, int r, int u, int v) {
        if (r < u || v < l) return 0;
        if (u <= l && r <= v) return st[id];
        int mid = (l + r) / 2;
        return query(id*2, l, mid, u, v) + query(id*2+1, mid+1, r, u, v);
    }
};

int main() {
    int n = 5;
    SegmentTree seg(n);
    seg.update(1, 1, n, 2, 3);
    seg.update(1, 1, n, 5, 7);
    cout << seg.query(1, 1, n, 1, 5); // 10
}
