/*
  bit_operations_coordinate_compression.cpp
  Nội dung:
    - Bit tricks (ví dụ: __builtin_popcount, lowbit)
    - Coordinate compression: chuyển giá trị rời rạc thành chỉ số nhỏ hơn để dùng
      trong Fenwick/segment tree hoặc map.
    - Ví dụ: n giá trị -> in chỉ số nén (1-based)
  Độ phức tạp: O(n log n) do sort hoặc map
*/
#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; if (!(cin >> n)) return 0;
    vector<long long> a(n);
    for (int i=0;i<n;i++) cin >> a[i];
    vector<long long> vals = a;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    // print compressed indices (1-based)
    for (int i=0;i<n;i++) {
        int idx = int(lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin()) + 1;
        cout << idx << (i+1==n?'\n':' ');
    }
    // bit trick examples:
    // __builtin_popcount, __builtin_ctz, lowbit
    long long x; cin >> x;
    cout << "__builtin_popcount(" << x << ") = " << __builtin_popcountll(x) << '\n';
    cout << "lowbit: " << (x & -x) << '\n';
    return 0;
}
