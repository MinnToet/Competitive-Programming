#include <bits/stdc++.h>
using namespace std;

/*
 🧩 Gợi ý:
 - Đây là ví dụ DP kinh điển: tính số Fibonacci thứ n.
 - Quy hoạch động dựa trên quan hệ:
        F(n) = F(n-1) + F(n-2)
 - Ta dùng mảng dp để lưu các giá trị đã tính để tránh tính lại.
*/

int main() {
    int n = 10;
    vector<long long> dp(n + 1, 0);
    dp[0] = 0; dp[1] = 1;
    for (int i = 2; i <= n; i++)
        dp[i] = dp[i - 1] + dp[i - 2];
    cout << "F(" << n << ") = " << dp[n];
}
