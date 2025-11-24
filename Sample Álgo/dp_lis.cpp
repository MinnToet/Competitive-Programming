#include <bits/stdc++.h>
using namespace std;

/*
 🧩 Gợi ý:
 - LIS (Longest Increasing Subsequence)
   Tìm độ dài dãy con tăng dài nhất.
 - Ý tưởng:
   dp[i] = độ dài LIS kết thúc tại phần tử i
   dp[i] = max(dp[j] + 1) với j < i và a[j] < a[i]
*/

int main() {
    vector<int> a = {10, 22, 9, 33, 21, 50, 41, 60};
    int n = a.size();
    vector<int> dp(n, 1);
    int ans = 1;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < i; j++)
            if (a[j] < a[i])
                dp[i] = max(dp[i], dp[j] + 1), ans = max(ans, dp[i]);

    cout << "Length of LIS = " << ans;
}
