/*
  Thành phần liên thông (Connected Components)
  --------------------------------------------
  - Mỗi thành phần liên thông là một tập đỉnh sao cho có đường đi giữa mọi cặp trong tập đó.
  - Sử dụng DFS hoặc BFS để đếm số lượng và liệt kê.

  Độ phức tạp: O(V + E)
*/

#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<bool> vis;

void dfs(int u, vector<int> &component) {
    vis[u] = true;
    component.push_back(u);
    for (int v : adj[u])
        if (!vis[v])
            dfs(v, component);
}

int main() {
    int n = 6;
    adj.assign(n + 1, {});
    auto add = [&](int u, int v){ adj[u].push_back(v); adj[v].push_back(u); };
    add(1,2); add(2,3); add(4,5);

    vis.assign(n + 1, false);
    int cnt = 0;
    for (int i = 1; i <= n; ++i)
        if (!vis[i]) {
            vector<int> comp;
            dfs(i, comp);
            ++cnt;
            cout << "Component " << cnt << ": ";
            for (int x : comp) cout << x << " ";
            cout << "\n";
        }

    cout << "\nTotal components: " << cnt << "\n";
}
