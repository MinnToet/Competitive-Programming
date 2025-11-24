// floyd_warshall.cpp
#include <bits/stdc++.h>
using namespace std;

// 🧩 Giải thích:
// Floyd–Warshall tìm đường đi ngắn nhất giữa MỌI cặp đỉnh.
// Độ phức tạp O(n³), thích hợp với đồ thị nhỏ (< 500 đỉnh).

int main() {
    const int INF = 1e9;
    int n = 4;
    vector<vector<int>> dist = {
        {0, 5, INF, 10},
        {INF, 0, 3, INF},
        {INF, INF, 0, 1},
        {INF, INF, INF, 0}
    };

    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (dist[i][k] < INF && dist[k][j] < INF)
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);

    for (auto &row : dist) {
        for (int d : row) cout << (d == INF ? -1 : d) << " ";
        cout << "\n";
    }
}
