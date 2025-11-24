// graph_bfs.cpp
#include <bits/stdc++.h>
using namespace std;

/*
🧩 Vấn đề:
  - Duyệt đồ thị theo chiều rộng, tìm đường đi ngắn nhất (trên đồ thị không trọng số).

🔍 Ý tưởng:
  - Dùng hàng đợi (queue).
  - Bắt đầu từ đỉnh nguồn s, duyệt lần lượt các đỉnh kề.
  - Mỗi đỉnh chỉ thăm 1 lần → tránh lặp vô hạn.

⏱️ Độ phức tạp:
  O(V + E)
*/

int main() {
    int n = 6;
    vector<vector<int>> adj = {
        {1, 2}, {0, 3, 4}, {0, 4}, {1, 5}, {1, 2, 5}, {3, 4}
    };

    vector<int> dist(n, -1);
    queue<int> q;
    int s = 0;
    dist[s] = 0;
    q.push(s);

    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u])
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
    }

    for (int d : dist) cout << d << " "; 
    // Output: 0 1 1 2 2 3
}
