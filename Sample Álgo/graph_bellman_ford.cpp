// graph_bellman_ford.cpp
#include <bits/stdc++.h>
using namespace std;

/*
🧩 Vấn đề:
  - Cho đồ thị có thể có cạnh âm.
  - Tìm đường đi ngắn nhất từ s, và phát hiện chu trình âm.

🔍 Ý tưởng:
  - Lặp n-1 lần, mỗi lần duyệt toàn bộ cạnh (u,v,w).
  - Nếu dist[v] > dist[u] + w thì cập nhật.
  - Sau đó kiểm tra chu trình âm bằng cách thử relax thêm 1 lần.

⏱️ Độ phức tạp:
  O(V * E)
*/

struct Edge { int u,v,w; };

int main() {
    int n = 5;
    vector<Edge> edges = {
        {0,1,-1}, {0,2,4}, {1,2,3}, {1,3,2}, {1,4,2},
        {3,2,5}, {3,1,1}, {4,3,-3}
    };

    vector<int> dist(n, 1e9);
    dist[0] = 0;

    for (int i = 1; i <= n-1; i++)
        for (auto e : edges)
            if (dist[e.u] != 1e9 && dist[e.v] > dist[e.u] + e.w)
                dist[e.v] = dist[e.u] + e.w;

    bool negCycle = false;
    for (auto e : edges)
        if (dist[e.v] > dist[e.u] + e.w)
            negCycle = true;

    if (negCycle) cout << "Negative cycle!";
    else for (int d : dist) cout << d << " ";
    // Output: 0 -1 2 -2 1
}
