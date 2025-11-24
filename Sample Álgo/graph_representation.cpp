/*
  Biểu diễn đồ thị (Graph Representation)
  --------------------------------------
  Có 3 dạng phổ biến:
    1️⃣ Danh sách kề (Adjacency List) → O(n + m), tiết kiệm bộ nhớ.
    2️⃣ Ma trận kề (Adjacency Matrix) → O(n^2), dùng khi đồ thị dày.
    3️⃣ Danh sách cạnh (Edge List) → tiện cho các thuật toán như Kruskal.

  Chọn cấu trúc tuỳ vào:
    - Loại đồ thị (hướng / vô hướng)
    - Mật độ cạnh (thưa hay dày)
*/

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n = 5; // số đỉnh
    vector<vector<int>> adj(n + 1);

    // thêm cạnh vô hướng
    auto add_edge = [&](int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    };

    add_edge(1, 2);
    add_edge(1, 3);
    add_edge(2, 4);
    add_edge(3, 5);

    cout << "Adjacency list:\n";
    for (int u = 1; u <= n; ++u) {
        cout << u << ": ";
        for (int v : adj[u]) cout << v << " ";
        cout << "\n";
    }

    // Ma trận kề
    vector<vector<int>> mat(n + 1, vector<int>(n + 1, 0));
    for (int u = 1; u <= n; ++u)
        for (int v : adj[u]) mat[u][v] = 1;

    cout << "\nAdjacency matrix:\n";
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) cout << mat[i][j] << " ";
        cout << "\n";
    }
}
