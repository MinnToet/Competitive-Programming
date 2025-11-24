// graph_floyd_warshall.cpp
#include <bits/stdc++.h>
using namespace std;

/*
🧩 Vấn đề:
  - Tìm khoảng cách ngắn nhất giữa mọi cặp đỉnh.

🔍 Ý tưởng:
  - dp[k][i][j] = đường đi ngắn nhất từ i → j chỉ qua các đỉnh ≤ k.
  - Rút gọn bộ nhớ: dp[i][j] = min(dp[i][j], dp[i][k] + dp[k][j]).

⏱️ Độ phức tạp:
  O(V^3)
*/

int main() {
    const int INF = 1e9;
    int n = 4;
    vector<vector<int>> dist = {
        {0, 5, INF, 10},
        {INF, 0, 3, INF},
        {INF, INF, 0, 1},
        {INF, INF, INF, 0}
    };

    for (int k=0;k<n;k++)
        for (int i=0;i<n;i++)
            for (int j=0;j<n;j++)
                if (dist[i][k] < INF && dist[k][j] < INF)
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);

    for (auto &row : dist) {
        for (int x : row)
            cout << (x == INF ? 999 : x) << " ";
        cout << "\n";
    }
    /*
    Output:
    0 5 8 9
    999 0 3 4
    999 999 0 1
    999 999 999 0
    */
}
