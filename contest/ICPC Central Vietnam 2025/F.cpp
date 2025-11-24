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

const ll MOD = 998244353;
signed main() {
    function<void(string)> fileio = [&](string Task) -> void {
        if (fopen((Task + ".inp").c_str(), "r")) {
            freopen((Task + ".inp").c_str(), "r", stdin);
            freopen((Task + ".out").c_str(), "w", stdout); 
        }
    }; fileio("");
    cin.tie(nullptr) -> sync_with_stdio(false);

    ll N, R, Xy, Yy;
    cin >> N >> R >> Xy >> Yy;

    int M;
    cin >> M;
    vector<pair<ll,ll>> targets(M);
    for (int i = 0; i < M; i++) cin >> targets[i].first >> targets[i].second;

    int x, K;
    cin >> x >> K;
    x--;  

    int H = K + 1;
    int S = (M + 1) * H;  

    auto idx = [&](int i, int h) { return i * H + h; };

     
    vector<vector<int>> adj(M + 1);  
    for (int i = 0; i < M; i++) {
        ll dx = Xy - targets[i].first;
        ll dy = Yy - targets[i].second;
        if (dx*dx + dy*dy <= R*R) adj[M].push_back(i);  
    }
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < M; j++) {
            ll dx = targets[i].first - targets[j].first;
            ll dy = targets[i].second - targets[j].second;
            if (dx*dx + dy*dy <= R*R) adj[i].push_back(j);
        }
    }
 
    vector<vector<ll>> base(S, vector<ll>(S,0));
    for (int i = 0; i <= M; i++) {
        for (int h = 0; h < H; h++) {
            for (int j : adj[i]) {
                int nh = h;
                if (j == x) nh = min(K, h+1);
                base[idx(i,h)][idx(j,nh)] = 1;
            }
        }
    }
 
    auto matmul = [&](vector<vector<ll>> &A, vector<vector<ll>> &B) {
        vector<vector<ll>> C(S, vector<ll>(S,0));
        for(int i=0;i<S;i++)
            for(int k=0;k<S;k++) if(A[i][k])
                for(int j=0;j<S;j++)
                    C[i][j] = (C[i][j] + A[i][k]*B[k][j]) % MOD;
        return C;
    };

    auto matpow = [&](vector<vector<ll>> M, ll e) {
        vector<vector<ll>> R(S, vector<ll>(S,0));
        for(int i=0;i<S;i++) R[i][i] = 1;
        while(e){
            if(e&1) R = matmul(R,M);
            M = matmul(M,M);
            e>>=1;
        }
        return R;
    };

    auto matN = matpow(base, N);
 
    vector<ll> v(S,0);
    v[idx(M,0)] = 1;  

    vector<ll> w(S,0);
    for(int i=0;i<S;i++)
        for(int j=0;j<S;j++)
            w[i] = (w[i] + matN[j][i]*v[j]) % MOD;

    ll P = 0, Q = 0;
    for(int i=0;i<M;i++){
        for(int h=0;h<H;h++){
            Q = (Q + w[idx(i,h)]) % MOD;
            if(h >= K) P = (P + w[idx(i,h)]) % MOD;
        }
    }

    cout << P << " " << Q << "\n";

    fprintf(stderr, "\n=====\nUsed: %.f ms\n", 1000.0 * clock() / CLOCKS_PER_SEC);
    return (0 ^ 0);
}
