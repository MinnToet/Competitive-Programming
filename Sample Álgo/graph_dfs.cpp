// graph_dfs.cpp
#include <bits/stdc++.h>
using namespace std;

/*
🧩 Vấn đề:
  - Duyệt đồ thị theo chiều sâu.
  - Ứng dụng: tìm thành phần liên thông, kiểm tra chu trình, tô màu, v.v.

🔍 Ý tưởng:
  - Dùng đệ quy hoặc stack.
  - Mỗi đỉnh khi thăm → đánh dấu visited[u] = true.

⏱️ Độ phức tạp:
  O(V + E)
*/

vector<vector<int>> adj;
vector<bool> vis;

void dfs(int u) {
    vis[u] = true;
    cout << u << " ";
    for (int v : adj[u])
        if (!vis[v]) dfs(v);
}

int main() {
    int n = 5;
    adj.assign(n, {});
    adj[0] = {1,2};
    adj[1] = {0,3};
    adj[2] = {0,4};
    adj[3] = {1};
    adj[4] = {2};

    vis.assign(n,false);
    dfs(0); // Output: 0 1 3 2 4 (một cách duyệt)
}
