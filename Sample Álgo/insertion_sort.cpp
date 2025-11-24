/*
  insertion_sort.cpp
  Mô tả:
    - Insertion Sort: duyệt từ trái sang phải, chèn phần tử hiện tại
      vào đúng vị trí trong phần đã sắp xếp bên trái.
    - Ổn định: có. Thời gian: O(n^2) worst-case, O(n) best-case (khi mảng đã gần như sắp).
    - Tốt cho mảng nhỏ hoặc mảng gần như đã sắp.
  Input:
    n
    a1 a2 ... an
*/
#include <bits/stdc++.h>
using namespace std;

void insertion_sort(vector<int>& a) {
    int n = a.size();
    for (int i = 1; i < n; ++i) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j+1] = a[j];
            --j;
        }
        a[j+1] = key;
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; if (!(cin >> n)) return 0;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    insertion_sort(a);
    for (int x : a) cout << x << ' ';
    cout << '\n';
    return 0;
}
