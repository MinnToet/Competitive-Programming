// bellman_ford.cpp
#include <bits/stdc++.h>
using namespace std;

// 🧩 Giải thích:
// Bellman-Ford tìm đường đi ngắn nhất (chấp nhận cạnh âm).
// Nếu sau n-1 lần cập nhật mà vẫn còn cải thiện → có chu trình âm.

struct Edge { int u, v, w; };

int main() {
    int n = 5, m = 7;
    vector<Edge> edges = {
        {0,1,6},{0,2,7},{1,2,8},{1,3,5},
        {1,4,-4},{2,3,-3},{3,4,9}
    };
    vector<int> dist(n, 1e9);
    dist[0] = 0;

    for (int i = 1; i < n; i++)
        for (auto e : edges)
            if (dist[e.u] + e.w < dist[e.v])
                dist[e.v] = dist[e.u] + e.w;

    bool hasNegCycle = false;
    for (auto e : edges)
        if (dist[e.u] + e.w < dist[e.v])
            hasNegCycle = true;

    if (hasNegCycle) cout << "Negative cycle!\n";
    else for (int i = 0; i < n; i++)
        cout << "dist[" << i << "] = " << dist[i] << "\n";
}
