// dfs_example.cpp
#include <bits/stdc++.h>
using namespace std;

// 🧩 Giải thích:
// DFS (duyệt theo chiều sâu) dùng stack/đệ quy.
// Ứng dụng: tìm thành phần liên thông, chu trình, cây bao trùm, v.v.

vector<vector<int>> adj;
vector<bool> visited;

void dfs(int u) {
    visited[u] = true;
    cout << u << " ";
    for (int v : adj[u])
        if (!visited[v]) dfs(v);
}

int main() {
    int n = 5;
    adj = {{1,2},{0,3},{0,3},{1,2,4},{3}};
    visited.assign(n, false);
    dfs(0); // 0 1 3 2 4
}
