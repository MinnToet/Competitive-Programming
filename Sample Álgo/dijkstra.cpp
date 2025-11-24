// dijkstra.cpp
#include <bits/stdc++.h>
using namespace std;

// 🧩 Giải thích:
// Dijkstra tìm đường đi ngắn nhất từ 1 nguồn đến các đỉnh khác (chỉ áp dụng với trọng số ≥ 0).
// Dùng priority_queue để chọn đỉnh có khoảng cách nhỏ nhất.

struct Edge { int v, w; };
vector<vector<Edge>> adj;
vector<int> dist;

void dijkstra(int start) {
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
    dist[start] = 0;
    pq.push({0, start});
    while (!pq.empty()) {
        auto [du, u] = pq.top(); pq.pop();
        if (du != dist[u]) continue;
        for (auto [v, w] : adj[u]) {
            if (dist[v] > du + w) {
                dist[v] = du + w;
                pq.push({dist[v], v});
            }
        }
    }
}

int main() {
    int n = 5;
    adj = {
        {{1,2},{2,4}},
        {{2,1},{3,7}},
        {{4,3}},
        {{4,1}},
        {}
    };
    dist.assign(n, 1e9);
    dijkstra(0);
    for (int i = 0; i < n; i++)
        cout << "dist[" << i << "] = " << dist[i] << "\n";
}

