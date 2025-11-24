/*
  priority_queue_demo.cpp
  Mô tả:
    - Minh họa cấu trúc heap / priority_queue trong C++ (max-heap và min-heap).
    - Ứng dụng: Dijkstra (khi kết hợp với graph), chọn k phần tử lớn nhất, mô phỏng.
  Phức tạp:
    - push/pop: O(log n), top: O(1).
  Ví dụ:
    - Đọc n số, in k phần tử lớn nhất theo thứ tự giảm dần (k <= n).
*/
#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,k;
    if (!(cin >> n >> k)) return 0;
    vector<long long> a(n);
    for (int i=0;i<n;i++) cin >> a[i];
    // min-heap giữ k phần tử lớn nhất
    priority_queue<long long, vector<long long>, greater<long long>> pq;
    for (int i=0;i<n;i++){
        if ((int)pq.size() < k) pq.push(a[i]);
        else if (a[i] > pq.top()) {
            pq.pop();
            pq.push(a[i]);
        }
    }
    vector<long long> ans;
    while (!pq.empty()){ ans.push_back(pq.top()); pq.pop(); }
    // hiện tại asc -> in giảm dần
    reverse(ans.begin(), ans.end());
    for (auto x: ans) cout << x << ' ';
    cout << '\n';
    return 0;
}
