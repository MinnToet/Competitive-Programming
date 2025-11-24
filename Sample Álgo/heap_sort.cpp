/*
  heap_sort.cpp
  Mô tả:
    - Heapsort: xây dựng max-heap rồi lần lượt lấy phần tử lớn nhất (root)
      đưa về cuối mảng và heapify phần còn lại.
    - Ổn định: không. Thời gian: O(n log n), bộ nhớ O(1) (in-place).
    - Cơ sở: sử dụng heap (binary heap).
  Input:
    n
    a1 a2 ... an
*/
#include <bits/stdc++.h>
using namespace std;

void heapify(vector<int>& a, int n, int i) {
    int largest = i;
    int l = 2*i+1, r = 2*i+2;
    if (l < n && a[l] > a[largest]) largest = l;
    if (r < n && a[r] > a[largest]) largest = r;
    if (largest != i) {
        swap(a[i], a[largest]);
        heapify(a, n, largest);
    }
}

void heap_sort(vector<int>& a) {
    int n = a.size();
    for (int i = n/2 - 1; i >= 0; --i) heapify(a, n, i);
    for (int i = n-1; i > 0; --i) {
        swap(a[0], a[i]); // move max to end
        heapify(a, i, 0); // heapify reduced heap
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; if (!(cin >> n)) return 0;
    vector<int> a(n);
    for (int i=0;i<n;i++) cin >> a[i];
    heap_sort(a);
    for (int x : a) cout << x << ' ';
    cout << '\n';
    return 0;
}
