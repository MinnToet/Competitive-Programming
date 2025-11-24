/*
  merge_sort.cpp
  Mô tả:
    - Merge Sort: kỹ thuật chia để trị. Chia mảng thành 2 nửa, đệ quy sắp xếp hai nửa,
      sau đó gộp (merge) hai nửa đã sắp.
    - Ổn định: có (nếu merge duy trì thứ tự tương đương).
    - Thời gian: O(n log n) 항상; Bộ nhớ: O(n) phụ trợ (hoặc O(1) với kỹ thuật in-place phức tạp).
  Input:
    n
    a1 a2 ... an
*/
#include <bits/stdc++.h>
using namespace std;

void merge_vec(vector<int>& a, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;
    vector<int> L(n1), R(n2);
    for (int i=0;i<n1;i++) L[i]=a[l+i];
    for (int i=0;i<n2;i++) R[i]=a[m+1+i];
    int i=0,j=0,k=l;
    while (i<n1 && j<n2) {
        if (L[i] <= R[j]) a[k++] = L[i++]; else a[k++]=R[j++];
    }
    while (i<n1) a[k++]=L[i++];
    while (j<n2) a[k++]=R[j++];
}

void merge_sort(vector<int>& a, int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    merge_sort(a, l, m);
    merge_sort(a, m+1, r);
    merge_vec(a, l, m, r);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; if (!(cin >> n)) return 0;
    vector<int> a(n);
    for (int i=0;i<n;i++) cin >> a[i];
    merge_sort(a, 0, n-1);
    for (int x : a) cout << x << ' ';
    cout << '\n';
    return 0;
}
