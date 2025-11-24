#include <bits/stdc++.h>
using namespace std;

/*
 🧩 Gợi ý:
 - Bài toán Knapsack 0-1:
    Cho n vật, mỗi vật có trọng lượng w[i] và giá trị v[i].
    Balo chứa tối đa W trọng lượng.
    Hỏi chọn vật nào để giá trị lớn nhất?
 - Công thức:
    dp[i][j] = max(dp[i-1][j], dp[i-1][j-w[i]] + v[i])
*/

int main() {
    int n = 4, W = 7;
    vector<int> w = {0, 1, 3, 4, 5};
    vector<int> v = {0, 1, 4, 5, 7};
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    for (int i = 1; i <= n; i++)
        for (int j = 0; j <= W; j++)
            if (j < w[i]) dp[i][j] = dp[i - 1][j];
            else dp[i][j] = max(dp[i - 1][j], dp[i - 1][j - w[i]] + v[i]);

    cout << "Max value = " << dp[n][W];
}
