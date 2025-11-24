#include <bits/stdc++.h>
using namespace std;

struct DSURollback {
    vector<int> parent, sz;
    stack<pair<int,int>> history;
    int components;

    DSURollback(int n): parent(n+1), sz(n+1,1), components(n) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int v) {
        while (v != parent[v]) v = parent[v];
        return v;
    }

    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        history.push({b, sz[a]});
        parent[b] = a;
        sz[a] += sz[b];
        components--;
        return true;
    }

    void rollback() {
        if (history.empty()) return;
        auto [b, old_sz_a] = history.top(); history.pop();
        int a = parent[b];
        sz[a] = old_sz_a;
        parent[b] = b;
        components++;
    }
};

int main() {
    DSURollback dsu(4);
    dsu.unite(1,2);
    dsu.unite(3,4);
    dsu.rollback();
    cout << dsu.components << "\n"; // 3
}
