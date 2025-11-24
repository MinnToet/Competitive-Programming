// graph_dijkstra.cpp
#include <bits/stdc++.h>
using namespace std;

/*
🧩 Vấn đề:
  - Cho đồ thị có trọng số dương.
  - Tìm đường đi ngắn nhất từ s đến các đỉnh còn lại.

🔍 Ý tưởng:
  - Dùng hàng đợi ưu tiên (priority_queue).
  - Mỗi lần lấy đỉnh có khoảng cách nhỏ nhất để relax các cạnh kề.

⏱️ Độ phức tạp:
  O((V + E) log V)
*/

int main() {
    int n = 6;
    vector<vector<pair<int,int>>> adj(n);
    auto add = [&](int u, int v, int w) { adj[u].push_back({v,w}); };

    add(0,1,7); add(0,2,9); add(0,5,14);
    add(1,2,10); add(1,3,15);
    add(2,3,11); add(2,5,2);
    add(3,4,6);  add(5,4,9);

    vector<int> dist(n, 1e9);
    dist[0] = 0;
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
    pq.push({0,0});

    while(!pq.empty()) {
        auto [d,u] = pq.top(); pq.pop();
        if (d != dist[u]) continue;
        for (auto [v,w] : adj[u])
            if (dist[v] > d + w) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
    }

    for (int i=0;i<n;i++) cout << dist[i] << " ";
    // Output: 0 7 9 20 20 11
}
