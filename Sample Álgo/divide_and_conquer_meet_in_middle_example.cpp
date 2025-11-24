/*
  divide_and_conquer_meet_in_middle_example.cpp
  Mô tả:
    - Ví dụ meet-in-the-middle: cho n<=40, chia làm 2 nửa, liệt kê tổng các subset của mỗi nửa,
      sau đó kết hợp bằng two-pointer để đếm số subset có tổng == S (hoặc <= S).
    - Ý tưởng: giảm bài toán từ O(2^n) => O(2^(n/2) * log(...)).
  Input:
    n S
    a1 ... an  (n <= 40)
*/
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; ll S;
    if (!(cin >> n >> S)) return 0;
    vector<ll> a(n);
    for (int i=0;i<n;i++) cin >> a[i];
    int n1 = n/2;
    int n2 = n - n1;
    vector<ll> A, B;
    for (int mask=0; mask < (1<<n1); ++mask) {
        ll sum = 0;
        for (int i=0;i<n1;i++) if (mask>>i & 1) sum += a[i];
        A.push_back(sum);
    }
    for (int mask=0; mask < (1<<n2); ++mask) {
        ll sum = 0;
        for (int i=0;i<n2;i++) if (mask>>i & 1) sum += a[n1 + i];
        B.push_back(sum);
    }
    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    // Count pairs (x in A, y in B) such that x + y == S
    ll cnt = 0;
    int i = 0, j = (int)B.size() - 1;
    while (i < (int)A.size() && j >= 0) {
        ll s = A[i] + B[j];
        if (s == S) {
            ll ca = 1, cb = 1;
            ll va = A[i]; ++i;
            while (i < (int)A.size() && A[i] == va) { ++ca; ++i; }
            ll vb = B[j]; --j;
            while (j >= 0 && B[j] == vb) { ++cb; --j; }
            cnt += ca * cb;
        } else if (s < S) ++i; else --j;
    }
    cout << cnt << '\n';
    return 0;
}
