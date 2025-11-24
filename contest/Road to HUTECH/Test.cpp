#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int T;
    cin >> T;
    while (T--) {
        int n, k;
        cin >> n >> k;
        vector<ll> a(n);
        for (auto &x : a) cin >> x;
        sort(a.begin(), a.end());

        ll ans = 0;
        // chỉ xét x lẻ (1, 3, 5, ...)
        for (int x = 1; x <= n; x += 2) {
            int m = (x - 1) / 2;   // số phần tử nằm bên dưới median
            ll sum = 0;
            int idx = n - 1;       // bắt đầu từ phần tử lớn nhất
 
            for (int t = 0; t <= k && idx >= 0; ++t) {
                sum += a[idx];
                idx -= (m + 1);
            }
            ans = max(ans, sum);
        }
        cout << ans << "\n";
    }
    return 0;
}
