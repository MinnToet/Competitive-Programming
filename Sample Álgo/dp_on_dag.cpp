// dp_on_dag.cpp
#include <bits/stdc++.h>
using namespace std;

/*
🧩 Vấn đề:
  - Cho đồ thị có hướng không chu trình (DAG).
  - Tìm đường đi dài nhất (hoặc ngắn nhất) từ 1 đỉnh nguồn.

🔍 Ý tưởng:
  - Sắp xếp topo các đỉnh.
  - dp[u] = độ dài đường đi dài nhất kết thúc tại u.
  - Khi duyệt theo thứ tự topo:
      dp[v] = max(dp[v], dp[u] + w(u,v))

⏱️ Độ phức tạp:
  O(V + E)
*/

int main() {
    int n = 6;
    vector<vector<pair<int,int>>> adj(n);
    // (u -> v, trọng số)
    adj[0] = {{1,5},{2,3}};
    adj[1] = {{3,6},{2,2}};
    adj[2] = {{4,4},{5,2},{3,7}};
    adj[3] = {{5,1}};
    adj[4] = {{5,2}};

    vector<int> indeg(n, 0);
    for (int u=0;u<n;u++) for (auto [v,w]:adj[u]) indeg[v]++;

    queue<int> q;
    for (int i=0;i<n;i++) if (!indeg[i]) q.push(i);

    vector<int> dp(n, 0);
    while(!q.empty()) {
        int u = q.front(); q.pop();
        for (auto [v,w]: adj[u]) {
            dp[v] = max(dp[v], dp[u] + w);
            if (--indeg[v]==0) q.push(v);
        }
    }

    cout << *max_element(dp.begin(), dp.end()); // Output: 17
}
