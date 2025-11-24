/*
  DFS & BFS
  ---------
  DFS (Depth-First Search):
    - Duyệt sâu, dùng stack hoặc đệ quy.
    - Ứng dụng: kiểm tra chu trình, tìm thành phần liên thông, backtracking.

  BFS (Breadth-First Search):
    - Duyệt rộng, dùng queue.
    - Ứng dụng: tìm đường đi ngắn nhất trong đồ thị không trọng số.

  Độ phức tạp: O(V + E)
*/

#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<bool> visited;

void dfs(int u) {
    visited[u] = true;
    cout << u << " ";
    for (int v : adj[u])
        if (!visited[v])
            dfs(v);
}

void bfs(int s) {
    queue<int> q;
    vector<bool> vis(adj.size(), false);
    q.push(s);
    vis[s] = true;

    while (!q.empty()) {
        int u = q.front(); q.pop();
        cout << u << " ";
        for (int v : adj[u])
            if (!vis[v]) {
                vis[v] = true;
                q.push(v);
            }
    }
}

int main() {
    int n = 6;
    adj.assign(n + 1, {});
    auto add = [&](int u, int v){ adj[u].push_back(v); adj[v].push_back(u); };
    add(1,2); add(1,3); add(2,4); add(3,5); add(5,6);

    cout << "DFS from node 1:\n";
    visited.assign(n + 1, false);
    dfs(1);

    cout << "\n\nBFS from node 1:\n";
    bfs(1);
}
