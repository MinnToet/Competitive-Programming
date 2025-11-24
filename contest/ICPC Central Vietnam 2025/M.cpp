#pragma GCC optimize("O3")
#pragma GCC optimize("unroll-loops")
#include <bits/stdc++.h>
#include <vector>
#include <utility>
#ifndef LOCAL
#define debug(x...) "LastDance"
#else
#define _NTH_ARG(_1, _2, _3, _4, _5, _6, N, ...) N
#define _FE_0(_CALL, ...)
#define _FE_1(_CALL, x) _CALL(x)
#define _FE_2(_CALL, x, ...) _CALL(x) _FE_1(_CALL, __VA_ARGS__)
#define _FE_3(_CALL, x, ...) _CALL(x) _FE_2(_CALL, __VA_ARGS__)
#define _FE_4(_CALL, x, ...) _CALL(x) _FE_3(_CALL, __VA_ARGS__)
#define _FE_5(_CALL, x, ...) _CALL(x) _FE_4(_CALL, __VA_ARGS__)
#define FOR_EACH_MACRO(MACRO, ...) _NTH_ARG(dummy, ##__VA_ARGS__, _FE_5, _FE_4, _FE_3, _FE_2, _FE_1, _FE_0) (MACRO, ##__VA_ARGS__)
#define out(x) #x " = " << x << "; "
#define debug(...) std::cerr << "Line " << __LINE__ << ": " FOR_EACH_MACRO(out, __VA_ARGS__) << std::endl
#endif

namespace {
    #define sz(x) int(x.size())
    #define bit(x, i) (((x) >> (i)) & 1)
    #define all(a)  (a).begin(), (a).end()
    #define rall(a) (a).rbegin(), (a).rend()
    #define Gint ([&]() { ll x; return std::cin >> x, x; } ())

    using ll = long long; 
    using ld = long double; 
    
    template <class T1, class T2> 
    bool chMax(T1 &a, T2 b) { return a < b && (a = b, true); }
    template <class T1, class T2> 
    bool chMin(T1 &a, T2 b) { return b < a && (a = b, true); }
    template<class T1, class T2>
    std::ostream &operator<<(std::ostream &os, const std::pair<T1, T2> &p) {
        return os << '{' << p.first << ", " << p.second << '}';
    }
    template <class T> using MaxHeap = std::priority_queue<T, std::vector<T>, std::less<T>>;
    template <class T> using MinHeap = std::priority_queue<T, std::vector<T>, std::greater<T>>;
    template <class T, class = std::decay_t<decltype(*begin(std::declval<T>()))>, class = std::enable_if_t<!std::is_same<T, std::string>::value>>
    std::ostream &operator<<(std::ostream &os, const T &c) {
        os << '[';
        for (auto it = c.begin(); it != c.end(); ++it) {
            os << &", "[2 * (it == c.begin())] << *it;
        }
        return os << ']';
    }

    const ld eps = 1e-6, pi = acos(-1);
    const ll mod = 1e9 + 7, e30 = 1ll << 30, e60 = 1ll << 60;
}

using namespace std;

using pii = pair<int,int>;
struct P {int x, y;}; 
ll di(pii a, pii b) { return abs(a.first - b.first) + abs(a.second - b.second); }

int pop(int x) {
    int c = 0;
    while (x) {
        x &= x - 1;
        c++;
    }
    return c;
}

ll vtg(vector<pii> &v, pii s) {
    int n = v.size();
    if (n == 0) return 0;
    vector<vector<ll>> d(n, vector<ll>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            d[i][j] = di(v[i], v[j]);

    vector<ll> tS(n);
    for (int i = 0; i < n; i++) tS[i] = di(s, v[i]);
    
    int N = 1 << n;
	vector<vector<ll>> dp(N, vector<ll>(n, 1e18));
    for (int i = 0; i < n; i++) dp[1 << i][i] = 0;
    
    for (int m = 0; m < N; m++) {
        int c = pop(m);
        for (int i = 0; i < n; i++) if (dp[m][i] < 1e18) {
            for (int j = 0; j < n; j++) if (!(m >> j & 1)) {
                int nm = m | (1 << j);
                dp[nm][j] = min(dp[nm][j], dp[m][i] + 1LL * c * d[i][j]);
            }
        }
    }
    ll ans = 4e18;
    for (int i = 0; i < n; i++)
        ans = min(ans, dp[N - 1][i] + 1LL * n * tS[i]);
    return ans;
}

void solve() {
    int n; cin >> n;
    vector<pii> p(n);
    for (int i = 0; i < n; i++) cin >> p[i].first >> p[i].second;

    pii A, B; 
	cin >> A.first >> A.second >> B.first >> B.second;

    ll ans = LLONG_MAX;
    for (int m = 0; m < (1 << n); m++) {
        vector<pii> a, b;
        for (int i = 0; i < n; i++) {
            if (m >> i & 1) a.push_back(p[i]);
            else b.push_back(p[i]);
        }
        ans = min(ans, vtg(a, A) + vtg(b, B));
    }
    cout << ans;
}

signed main() {
    function<void(string)> fileio = [&](string Task) -> void {
        if (fopen((Task + ".inp").c_str(), "r")) {
            freopen((Task + ".inp").c_str(), "r", stdin);
            freopen((Task + ".out").c_str(), "w", stdout); 
        }
    }; fileio("");
    cin.tie(nullptr) -> sync_with_stdio(false);

    solve();

    fprintf(stderr, "\n=====\nUsed: %.f ms\n", 1000.0 * clock() / CLOCKS_PER_SEC);
    return (0 ^ 0);
}
