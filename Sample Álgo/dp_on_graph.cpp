#include <bits/stdc++.h>
using namespace std;

/*
 🧩 Gợi ý:
 - DP trên đồ thị thường dùng khi đồ thị có hướng và không chu trình (DAG).
 - Bài toán: tìm đường đi dài nhất trong DAG.
 - dp[u] = độ dài đường đi dài nhất bắt đầu tại u
 - Công thức:
   dp[u] = max(dp[v] + 1) với mọi cạnh u → v
*/

int n, m;
vector<int> adj[100005], dp;
vector<int> topo;
vector<int> indeg;

void topo_sort() {
    queue<int> q;
    for (int i = 1; i <= n; i++) if (indeg[i] == 0) q.push(i);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        topo.push_back(u);
        for (int v : adj[u]) if (--indeg[v] == 0) q.push(v);
    }
}

int main() {
    cin >> n >> m;
    indeg.assign(n + 1, 0);
    dp.assign(n + 1, 0);
    for (int i = 0; i < m; i++) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        indeg[v]++;
    }

    topo_sort();
    for (int u : topo)
        for (int v : adj[u])
            dp[v] = max(dp[v], dp[u] + 1);

    cout << "Longest path in DAG = " << *max_element(dp.begin(), dp.end());
}
