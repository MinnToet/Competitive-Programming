#pragma GCC optimize("O3")
#pragma GCC optimize("unroll-loops")
#include <bits/stdc++.h>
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

const int MAXN = 2e5 + 1, base = 311;

int n, q, Pow[MAXN], Inv[MAXN];
string s;
pair<int, int> bit[MAXN];

void update(int x, int vF, int vB) {
    for (; x < MAXN; x += x & -x) {
        bit[x].first = (bit[x].first + vF) % mod;
        bit[x].second = (bit[x].second + vB) % mod;
    }
}

pair<int, int> get(int x) {
    pair<int, int> res = { 0, 0 };
    for (; x > 0; x -= x & -x) {
        res.first = (res.first + bit[x].first) % mod;
        res.second = (res.second + bit[x].second) % mod;
    }
    return res;
}

bool check(int l, int r) {
    pair<int, int> resR = get(r);
    pair<int, int> resL = get(l-1);
    return 1ll * (resR.first - resL.first + mod) * Inv[n-r] % mod == 1ll * (resR.second - resL.second + mod) * Inv[l-1] % mod;
}

int powMod(int a, int b) {
    int res = 1;
    while (b > 0) {
        if (b & 1) { res = 1ll * res * a % mod; }
        a = 1ll * a * a % mod;
        b >>= 1;
    }
    return res;
}

signed main() {
    std::function<void(std::string)> fileio = [&](std::string Task) -> void {
        if (fopen((Task + ".inp").c_str(), "r")) {
            freopen((Task + ".inp").c_str(), "r", stdin);
            freopen((Task + ".out").c_str(), "w", stdout); 
        }
    }; fileio("");
    std::cin.tie(nullptr) -> sync_with_stdio(false);

    cin >> n >> q >> s;
    s = '-' + s;

    Pow[0] = 1;
    for (int i = 1; i <= n; i++) Pow[i] = 1ll * Pow[i-1] * base % mod;
    Inv[n] = powMod(Pow[n], mod - 2);
    for (int i = n-1; i >= 0; i--) Inv[i] = 1ll * Inv[i+1] * base % mod;
    
    for (int i = 1; i <= n; i++) {
        int vF = 1ll * s[i] * Pow[n-i] % mod;
        int vB = 1ll * s[i] * Pow[i-1] % mod;
        update(i, vF, vB);
    }        
    while (q--) {
        int op; cin >> op;

        if (op == 1) {
            int pos;
            char c;
            cin >> pos >> c;

            int vF = 1ll * (c - s[pos] + mod) * Pow[n-pos] % mod;
            int vB = 1ll * (c - s[pos] + mod) * Pow[pos-1] % mod;
            s[pos] = c;

            update(pos, vF, vB);
        } else {
            int l, r; cin >> l >> r;
            cout << (check(l, r) ? "YES\n" : "NO\n");
        }
    }

    fprintf(stderr, "\n=====\nUsed: %.f ms\n", 1000.0 * clock() / CLOCKS_PER_SEC);
    return (0 ^ 0);
}
