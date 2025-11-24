/*
  Topological Sort (Sắp xếp topo)
  -------------------------------
  - Dùng cho đồ thị có hướng không chu trình (DAG).
  - Thứ tự topo đảm bảo: nếu có cạnh u → v thì u đứng trước v.
  - Có 2 cách:
    + DFS (post-order)
    + BFS (Kahn’s algorithm)

  Ứng dụng: lập lịch công việc, thứ tự biên dịch, dependency graph.

  Độ phức tạp: O(V + E)
*/

#include <bits/stdc++.h>
using namespace std;

// Kahn’s Algorithm
vector<int> topoKahn(vector<vector<int>>& adj) {
    int n = adj.size() - 1;
    vector<int> indeg(n + 1, 0);
    for (int u = 1; u <= n; ++u)
        for (int v : adj[u])
            indeg[v]++;

    queue<int> q;
    for (int i = 1; i <= n; ++i)
        if (indeg[i] == 0)
            q.push(i);

    vector<int> order;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int v : adj[u])
            if (--indeg[v] == 0)
                q.push(v);
    }
    return order;
}

int main() {
    int n = 6;
    vector<vector<int>> adj(n + 1);
    auto add = [&](int u, int v){ adj[u].push_back(v); };
    add(1,2); add(1,3); add(3,4); add(2,4); add(4,5); add(5,6);

    vector<int> topo = topoKahn(adj);
    cout << "Topological order:\n";
    for (int x : topo) cout << x << " ";
}
