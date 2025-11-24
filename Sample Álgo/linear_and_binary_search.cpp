/*
  linear_and_binary_search.cpp
  Mô tả:
    - Linear search: O(n), quét tuần tự.
    - Binary search: O(log n), yêu cầu mảng đã sắp xếp.
  Input:
    n
    a1 a2 ... an
    q
    q dòng truy vấn: x
  Output:
    mỗi truy vấn in "linear idx / binary idx" (-1 nếu không tìm thấy)
*/
#include <bits/stdc++.h>
using namespace std;

int linear_search(const vector<int>& a, int x){
    for (int i=0;i<(int)a.size();++i) if (a[i]==x) return i;
    return -1;
}

int binary_search_idx(const vector<int>& a, int x){
    int l=0, r=(int)a.size()-1;
    while (l<=r){
        int m = l + (r-l)/2;
        if (a[m]==x) return m;
        else if (a[m] < x) l = m+1;
        else r = m-1;
    }
    return -1;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; if (!(cin >> n)) return 0;
    vector<int> a(n);
    for (int i=0;i<n;i++) cin >> a[i];
    int q; cin >> q;
    while (q--) {
        int x; cin >> x;
        cout << "linear " << linear_search(a, x) << " / binary " << binary_search_idx(a, x) << '\n';
    }
    return 0;
}
