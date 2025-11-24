#include <bits/stdc++.h>
using namespace std;

/*
 🧩 Gợi ý:
 - DP trên cây dùng khi bài toán có dạng “tính kết quả dựa trên các con”.
 - Ví dụ: Tìm tập độc lập lớn nhất (không có 2 đỉnh kề nhau).
 - dp[u][0]: giá trị tốt nhất khi KHÔNG chọn u
 - dp[u][1]: giá trị tốt nhất khi CÓ chọn u
 - Công thức:
   dp[u][0] = sum(max(dp[v][0], dp[v][1]))
   dp[u][1] = 1 + sum(dp[v][0])
*/

const int MAXN = 100005;
vector<int> adj[MAXN];
int dp[MAXN][2];
int n;

void dfs(int u, int p) {
    dp[u][0] = 0;
    dp[u][1] = 1;
    for (int v : adj[u]) {
        if (v == p) continue;
        dfs(v, u);
        dp[u][0] += max(dp[v][0], dp[v][1]);
        dp[u][1] += dp[v][0];
    }
}

int main() {
    cin >> n;
    for (int i = 0; i < n - 1; i++) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    dfs(1, -1);
    cout << "Maximum independent set size = " << max(dp[1][0], dp[1][1]);
}
