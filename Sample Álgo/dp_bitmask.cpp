#include <bits/stdc++.h>
using namespace std;

/*
 🧩 Gợi ý:
 - DP Bitmask dùng khi có trạng thái chọn/bỏ nhiều phần tử (thường n ≤ 20).
 - Ví dụ: Bài toán người du lịch (TSP).
 - dp[mask][i]: chi phí nhỏ nhất để đi qua tất cả thành phố trong mask, kết thúc tại i.
 - Công thức:
   dp[mask][i] = min(dp[mask ^ (1 << i)][j] + cost[j][i])
*/

int main() {
    int n = 4;
    vector<vector<int>> cost = {
        {0, 20, 42, 35},
        {20, 0, 30, 34},
        {42, 30, 0, 12},
        {35, 34, 12, 0}
    };
    int N = 1 << n;
    vector<vector<int>> dp(N, vector<int>(n, 1e9));
    dp[1][0] = 0;

    for (int mask = 1; mask < N; mask++) {
        for (int i = 0; i < n; i++) {
            if (!(mask & (1 << i))) continue;
            for (int j = 0; j < n; j++) {
                if (mask & (1 << j))
                    dp[mask][i] = min(dp[mask][i], dp[mask ^ (1 << i)][j] + cost[j][i]);
            }
        }
    }

    int ans = 1e9;
    for (int i = 1; i < n; i++)
        ans = min(ans, dp[N - 1][i] + cost[i][0]);
    cout << "TSP min cost = " << ans;
}
