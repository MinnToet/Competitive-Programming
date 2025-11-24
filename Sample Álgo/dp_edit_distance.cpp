#include <bits/stdc++.h>
using namespace std;

/*
 🧩 Gợi ý:
 - Edit Distance: số phép biến đổi ít nhất để biến s1 thành s2.
 - 3 phép: chèn, xóa, thay thế.
 - Công thức:
   dp[i][j] = min(
        dp[i-1][j] + 1,        // xóa
        dp[i][j-1] + 1,        // chèn
        dp[i-1][j-1] + cost)   // thay nếu ký tự khác
*/

int main() {
    string s1 = "kitten", s2 = "sitting";
    int n = s1.size(), m = s2.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1));

    for (int i = 0; i <= n; i++) dp[i][0] = i;
    for (int j = 0; j <= m; j++) dp[0][j] = j;

    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++) {
            int cost = (s1[i - 1] == s2[j - 1]) ? 0 : 1;
            dp[i][j] = min({
                dp[i - 1][j] + 1,
                dp[i][j - 1] + 1,
                dp[i - 1][j - 1] + cost
            });
        }

    cout << "Edit distance = " << dp[n][m];
}
