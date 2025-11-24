// dp_tsp_bitmask.cpp
#include <bits/stdc++.h>
using namespace std;

/*
🧩 Vấn đề:
  - Bài toán người du lịch (TSP): tìm đường đi ngắn nhất qua tất cả thành phố.

🔍 Ý tưởng:
  - dp[mask][u] = quãng đường ngắn nhất khi đã đi qua tập mask và kết thúc ở u.
  - mask biểu diễn tập các đỉnh đã đi (bitmask).
  - Chuyển trạng thái:
      dp[mask][u] = min(dp[mask ^ (1<<u)][v] + cost[v][u])

⏱️ Độ phức tạp:
  O(n^2 * 2^n)
*/

int main() {
    int n = 4;
    vector<vector<int>> cost = {
        {0, 20, 42, 35},
        {20, 0, 30, 34},
        {42, 30, 0, 12},
        {35, 34, 12, 0}
    };

    const int INF = 1e9;
    int N = 1 << n;
    vector<vector<int>> dp(N, vector<int>(n, INF));
    dp[1][0] = 0; // bắt đầu từ 0

    for (int mask = 1; mask < N; mask++) {
        for (int u = 0; u < n; u++) if (mask & (1 << u)) {
            for (int v = 0; v < n; v++) if (!(mask & (1 << v))) {
                dp[mask | (1 << v)][v] = min(dp[mask | (1 << v)][v],
                                             dp[mask][u] + cost[u][v]);
            }
        }
    }

    int ans = INF;
    for (int u = 1; u < n; u++) ans = min(ans, dp[N-1][u] + cost[u][0]);
    cout << ans; // Output: 97
}
