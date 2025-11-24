#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    ll D;
    cin >> N >> D;#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
const int64 MOD = 1000000007LL;

int64 pow(int64 a, int64 b) {
    a %= MOD;
    if (a < 0) a += MOD;
    if (a == 0 && b == 0) return 1;
    int64 res = 1;
    while (b > 0) {
        if (b & 1) res = (res * a) % MOD;
        a = (a * a) % MOD;
        b >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin >> n;
    while (n--) {
        long long a, b;
        cin >> a >> b;
        cout << pow(a, b) << '\n';
    }
    return 0;
}

    vector<pair<ll,ll>> pts(N);
    for (int i = 0; i < N; i++) cin >> pts[i].first >> pts[i].second;

    ll xmin = LLONG_MAX, xmax = LLONG_MIN;
    ll ymin = LLONG_MAX, ymax = LLONG_MIN;
    for (auto [x, y] : pts) {
        xmin = min(xmin, x);
        xmax = max(xmax, x);
        ymin = min(ymin, y);
        ymax = max(ymax, y);
    }

    xmin -= D;
    xmax += D;
    ymin -= D;
    ymax += D;

    long long cnt = 0;
    for (ll x = xmin; x <= xmax; x++) {
        for (ll y = ymin; y <= ymax; y++) {
            ll sum = 0;
            for (auto [xi, yi] : pts) {
                sum += abs(x - xi) + abs(y - yi);
                if (sum > D) break; // cắt sớm
            }
            if (sum <= D) cnt++;
        }
    }

    cout << cnt << "\n";
    return 0;
}
