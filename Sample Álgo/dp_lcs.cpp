// dp_lcs.cpp
#include <bits/stdc++.h>
using namespace std;

/*
🧩 Vấn đề:
  - Tìm độ dài dãy con chung dài nhất giữa hai chuỗi.

🔍 Ý tưởng:
  - dp[i][j] = độ dài LCS của x[1..i] và y[1..j].
  - Nếu x[i] == y[j]: dp[i][j] = dp[i-1][j-1] + 1
    ngược lại: dp[i][j] = max(dp[i-1][j], dp[i][j-1])

⏱️ Độ phức tạp:
  O(n*m)
*/

int main() {
    string x = "abcde", y = "ace";
    int n = x.size(), m = y.size();
    vector<vector<int>> dp(n+1, vector<int>(m+1, 0));

    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            if (x[i-1] == y[j-1])
                dp[i][j] = dp[i-1][j-1] + 1;
            else
                dp[i][j] = max(dp[i-1][j], dp[i][j-1]);

    cout << dp[n][m]; // Output: 3 ("ace")
}
