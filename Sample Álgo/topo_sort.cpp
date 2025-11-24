// topo_sort.cpp
#include <bits/stdc++.h>
using namespace std;

// 🧩 Giải thích:
// Topo sort áp dụng cho đồ thị có hướng không chu trình (DAG).
// Ứng dụng: sắp xếp thứ tự phụ thuộc, lập lịch công việc.

vector<vector<int>> adj;
vector<int> indeg;

vector<int> topoSort(int n) {
    queue<int> q;
    for (int i = 0; i < n; i++)
        if (indeg[i] == 0) q.push(i);
    vector<int> order;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int v : adj[u]) {
            if (--indeg[v] == 0)
                q.push(v);
        }
    }
    return order;
}

int main() {
    int n = 6;
    adj = {{1,2},{3},{3,4},{5},{5},{}};
    indeg = {0,1,1,2,1,2};
    auto order = topoSort(n);
    for (int x : order) cout << x << " ";
}
