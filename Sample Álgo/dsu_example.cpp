
#include <bits/stdc++.h>
using namespace std;

// Giải thích:
// DSU quản lý các tập hợp rời nhau, hỗ trợ:
// - find(u): tìm “cha đại diện” của phần tử u.
// - unite(u, v): hợp hai tập có chứa u và v.
//
// Ứng dụng: tìm thành phần liên thông, Kruskal MST, dynamic connectivity.

struct DSU {
    vector<int> parent, sz;
    DSU(int n) {
        parent.resize(n + 1);
        sz.assign(n + 1, 1);
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int u) {
        return (u == parent[u] ? u : parent[u] = find(parent[u]));
    }
    void unite(int u, int v) {
        u = find(u), v = find(v);
        if (u == v) return;
        if (sz[u] < sz[v]) swap(u, v);
        parent[v] = u;
        sz[u] += sz[v];
    }
};

int main() {
    DSU dsu(5);
    dsu.unite(1, 2);
    dsu.unite(3, 4);
    cout << (dsu.find(1) == dsu.find(2)) << "\n"; // 1 (cùng tập)
    cout << (dsu.find(1) == dsu.find(3)) << "\n"; // 0 (khác tập)
}
