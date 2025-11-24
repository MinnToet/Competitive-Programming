
/*
  selection_sort.cpp
  Mô tả:
    - Selection Sort: mỗi lần chọn phần tử nhỏ nhất từ phần chưa sắp xếp
      và đưa về vị trí tiếp theo của mảng đã sắp xếp.
    - Ổn định: không ổn định (thường). Thời gian: O(n^2) luôn.
    - Khi dùng cho mảng nhỏ (n <= ~50) có thể tiện và dễ cài.
  Input:
    n
    a1 a2 ... an
*/
#include <bits/stdc++.h>
using namespace std;

void selection_sort(vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n-1; ++i) {
        int mn = i;
        for (int j = i+1; j < n; ++j)
            if (a[j] < a[mn]) mn = j;
        swap(a[i], a[mn]);
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; if (!(cin >> n)) return 0;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    selection_sort(a);
    for (int x : a) cout << x << ' ';
    cout << '\n';
    return 0;
}
