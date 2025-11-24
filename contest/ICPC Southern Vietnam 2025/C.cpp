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

struct Node {
    int nxt[26], f;
    vector<int> out;
    Node() { fill(nxt, nxt+26, -1); f = 0; }
};

vector<Node> t;
vector<long long> w;
vector<vector<int>> p;

void build(vector<string> &s) {
    t.push_back(Node());
    for (size_t i = 0; i < s.size(); i++) {
        int u = 0;
        for (char c : s[i]) {
            int x = c - 'a';
            if (t[u].nxt[x] == -1) {
                t[u].nxt[x] = t.size();
                t.push_back(Node());
            }
            u = t[u].nxt[x];
        }
        t[u].out.push_back(i);
    }
    queue<int> q;
    for (int x = 0; x < 26; x++) {
        if (t[0].nxt[x] != -1) { t[t[0].nxt[x]].f = 0; q.push(t[0].nxt[x]); }
        else t[0].nxt[x] = 0;
    }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int x = 0; x < 26; x++) {
            int v = t[u].nxt[x];
            if (v != -1) {
                int f = t[u].f;
                while (t[f].nxt[x] == -1) f = t[f].f;
                t[v].f = t[f].nxt[x];
                for (int i : t[t[v].f].out) t[v].out.push_back(i);
                q.push(v);
            }
        }
    }
}


signed main() {
    function<void(string)> fileio = [&](string Task) -> void {
        if (fopen((Task + ".inp").c_str(), "r")) {
            freopen((Task + ".inp").c_str(), "r", stdin);
            freopen((Task + ".out").c_str(), "w", stdout); 
        }
    }; fileio("");
    cin.tie(nullptr) -> sync_with_stdio(false);

    size_t n, q;
    cin >> n >> q;
    vector<string> s(n);
    w.resize(n);
    p.resize(n);
    for (size_t i = 0; i < n; i++) cin >> s[i] >> w[i];
    string txt;
    cin >> txt;
    build(s);
    int st = 0;
    for (size_t i = 0; i < txt.size(); i++) {
        int x = txt[i] - 'a';
        while (t[st].nxt[x] == -1) st = t[st].f;
        st = t[st].nxt[x];
        for (int j : t[st].out) p[j].push_back(i);
    }
    while (q--) {
        int l, r;
        cin >> l >> r;
        l--; r--;
        long long ans = 0;
        for (size_t i = 0; i < n; i++) {
            if (p[i].empty()) continue;
            int len = s[i].size();
            int L = l + len - 1, R = r;
            if (L > R) continue;
            auto it1 = lower_bound(p[i].begin(), p[i].end(), L);
            auto it2 = upper_bound(p[i].begin(), p[i].end(), R);
            ans += w[i] * (it2 - it1);
        }
        cout << ans << "\n";
    }

    fprintf(stderr, "\n=====\nUsed: %.f ms\n", 1000.0 * clock() / CLOCKS_PER_SEC);
    return (0 ^ 0);
}
