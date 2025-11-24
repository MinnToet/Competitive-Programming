// dp_divide_conquer_opt.cpp
#include <bits/stdc++.h>
using namespace std;

/*
🧩 Vấn đề:
  - Một số dạng DP có thể tối ưu bằng chia để trị.
  - Dạng cơ bản: dp[k][i] = min_{j < i}(dp[k-1][j] + C(j, i))
  - Nếu C(j, i) có tính chất "quadrangle inequality" & argmin đơn điệu thì có thể tối ưu bằng Divide & Conquer.

🔍 Ý tưởng:
  - Tính dp[k][l..r], ta chỉ cần xét j trong [optL, optR].
  - Duyệt midpoint m = (l+r)/2, tìm best j cho m → gọi đệ quy 2 nửa.

⏱️ Độ phức tạp:
  O(K * N * log N)
*/

const int INF = 1e9;
int n = 5, K = 2;
int cost(int j, int i) {
    // Ví dụ: chi phí là (i - j)^2
    return (i - j) * (i - j);
}

vector<vector<int>> dp, opt;

void compute(int k, int l, int r, int optL, int optR) {
    if (l > r) return;
    int m = (l + r) / 2;
    pair<int,int> best = {INF, -1};
    for (int j = optL; j <= min(m, optR); j++) {
        int val = dp[k-1][j] + cost(j, m);
        if (val < best.first) best = {val, j};
    }
    dp[k][m] = best.first;
    opt[k][m] = best.second;
    compute(k, l, m-1, optL, best.second);
    compute(k, m+1, r, best.second, optR);
}

int main() {
    dp.assign(K+1, vector<int>(n+1, INF));
    opt.assign(K+1, vector<int>(n+1, 0));
    dp[0][0] = 0;

    for (int k = 1; k <= K; k++) compute(k, 1, n, 0, n);
    cout << dp[K][n];
}
