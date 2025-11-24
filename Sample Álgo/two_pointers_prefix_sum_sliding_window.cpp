/*
  two_pointers_prefix_sum_sliding_window.cpp
  Nội dung:
    - Two pointers: hai con trỏ l,r dùng cho mảng đã sắp hoặc khi khai thác tính monotone.
      Ví dụ: tìm đoạn liên tiếp có tổng <= K tối đa dài nhất (mảng không âm).
    - Prefix sum: tính nhanh tổng đoạn -> sum(l..r)=pref[r]-pref[l-1].
    - Sliding window: khi điều kiện có thể duy trì bằng cập nhật incremental khi dịch cửa sổ.
  Input demo:
    n K
    a1 a2 ... an  (giả sử không âm)
  Output:
    độ dài đoạn dài nhất có tổng <= K
  Độ phức tạp: O(n)
*/
#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; long long K;
    if (!(cin >> n >> K)) return 0;
    vector<long long> a(n);
    for (int i=0;i<n;i++) cin >> a[i];
    int l=0;
    long long cur=0;
    int best = 0;
    for (int r=0;r<n;r++){
        cur += a[r];
        while (l<=r && cur > K) {
            cur -= a[l++];
        }
        best = max(best, r - l + 1);
    }
    cout << best << '\n';
    return 0;
}
