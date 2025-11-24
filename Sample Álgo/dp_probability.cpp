#include <bits/stdc++.h>
using namespace std;

/*
 🧩 Gợi ý:
 - DP xác suất dùng để tính xác suất đạt trạng thái mong muốn sau nhiều bước.
 - Ví dụ: tung đồng xu n lần, xác suất có ít nhất k lần ngửa.
 - dp[i][j]: xác suất có j lần ngửa sau i lần tung.
 - Công thức:
   dp[i][j] = 0.5 * dp[i-1][j-1] + 0.5 * dp[i-1][j]
*/

int main() {
    int n = 5, k = 3;
    vector<vector<double>> dp(n + 1, vector<double>(n + 1, 0.0));
    dp[0][0] = 1.0;

    for (int i = 1; i <= n; i++)
        for (int j = 0; j <= i; j++) {
            dp[i][j] += 0.5 * dp[i - 1][j];
            if (j > 0) dp[i][j] += 0.5 * dp[i - 1][j - 1];
        }

    double ans = 0;
    for (int j = k; j <= n; j++) ans += dp[n][j];
    cout << fixed << setprecision(5)
         << "P(at least " << k << " heads) = " << ans;
}
