// bfs_example.cpp
#include <bits/stdc++.h>
using namespace std;

// 🧩 Giải thích:
// BFS duyệt theo lớp, dùng queue.
// Ứng dụng: tìm đường đi ngắn nhất trong đồ thị vô hướng có trọng số = 1.

vector<vector<int>> adj;
vector<int> dist;

void bfs(int start) {
    queue<int> q;
    q.push(start);
    dist[start] = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u])
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
    }
}

int main() {
    int n = 6;
    adj = {{1,2},{0,3},{0,3,4},{1,2,5},{2},{3}};
    dist.assign(n, -1);
    bfs(0);
    for (int i = 0; i < n; i++) cout << "dist[" << i << "] = " << dist[i] << "\n";
}
