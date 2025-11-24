#include <bits/stdc++.h>
using namespace std;

/*
 🧩 Gợi ý:
 - DP trên ma trận phổ biến trong các bài "đi từ (0,0) → (n-1,m-1)".
 - Công thức tổng quát:
   dp[i][j] = cost[i][j] + min(dp[i-1][j], dp[i][j-1])
*/

int main() {
    vector<vector<int>> a = {
        {1, 3, 1},
        {1, 5, 1},
        {4, 2, 1}
    };
    int n = a.size(), m = a[0].size();
    vector<vector<int>> dp(n, vector<int>(m, 0));

    dp[0][0] = a[0][0];
    for (int i = 1; i < n; i++) dp[i][0] = dp[i - 1][0] + a[i][0];
    for (int j = 1; j < m; j++) dp[0][j] = dp[0][j - 1] + a[0][j];

    for (int i = 1; i < n; i++)
        for (int j = 1; j < m; j++)
            dp[i][j] = a[i][j] + min(dp[i - 1][j], dp[i][j - 1]);

    cout << "Min path sum = " << dp[n - 1][m - 1];
}
