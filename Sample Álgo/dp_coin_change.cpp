#include <bits/stdc++.h>
using namespace std;

/*
 🧩 Gợi ý:
 - Coin Change: có các mệnh giá coins[], cần đổi thành số tiền N nhỏ nhất số đồng.
 - dp[i] = min số đồng để tạo ra i
 - Công thức:
   dp[i] = min(dp[i], dp[i - coin] + 1)
*/

int main() {
    vector<int> coins = {1, 3, 4};
    int N = 6;
    const int INF = 1e9;
    vector<int> dp(N + 1, INF);
    dp[0] = 0;

    for (int i = 1; i <= N; i++)
        for (int c : coins)
            if (i >= c) dp[i] = min(dp[i], dp[i - c] + 1);

    cout << "Min coins to make " << N << " = " << dp[N];
}
