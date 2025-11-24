#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 998244353;

struct Mat {
    ll a, b, c, d;
    Mat operator*(const Mat &other) const {
        return {
            (a * other.a + b * other.c) % MOD,
            (a * other.b + b * other.d) % MOD,
            (c * other.a + d * other.c) %MOD,
            (c * other.b + d * other.d) %MOD
        };
    }
};

Mat paoo(Mat m, ll n) {
    Mat res = {1, 0, 0, 1};  
    while(n) {
        if(n & 1) res = res * m;
        m = m * m;
        n >>= 1;
    }
    return res;
}

ll fib(ll n) {
    if(n == 0) return 0;
    Mat m = {1, 1, 1, 0};
    Mat res = paoo(m, n - 1);
    return res.a;
}

int main() {
    ll n, k;
    cin >> n >> k;
    if(k == 1) {
        ll ans = (fib(n + 2) - 1 + MOD) % MOD;
        cout << ans << "\n";
    } else {
        ll fn = fib(n);
        ll fn1 = fib(n + 1);
        ll ans = fn * fn1 % MOD;
        cout << ans << "\n";
    }
}
