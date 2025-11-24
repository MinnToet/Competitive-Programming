/*
  multiset_sliding_window.cpp
  Mô tả:
    - Dùng multiset (balanced BST) để duy trì cửa sổ kích thước k và truy vấn max/min trong O(log n).
    - Ứng dụng: sliding window maximum/minimum, k-th order statistic trong cửa sổ.
  Phức tạp:
    - insert/erase/find: O(log n).
  Input:
    n k
    a1 ... an
  Output:
    max mỗi cửa sổ size k
*/
#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,k; if (!(cin >> n >> k)) return 0;
    vector<int> a(n);
    for (int i=0;i<n;i++) cin >> a[i];
    multiset<int> win;
    for (int i=0;i<n;i++){
        win.insert(a[i]);
        if (i >= k) {
            win.erase(win.find(a[i-k]));
        }
        if (i >= k-1) {
            // max trong cửa sổ
            cout << *prev(win.end()) << (i==n-1?'\n':' ');
        }
    }
    return 0;
}
