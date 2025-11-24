#pragma GCC optimize("O3")
#pragma GCC optimize("unroll-loops")
#include <bits/stdc++.h>
#ifndef LOCAL
#define debug(x...) "LastDance"
#else
#define _NTH_ARG(_1,_2,_3,_4,_5,_6,N,...) N
#define _FE_0(_CALL,...)
#define _FE_1(_CALL,x) _CALL(x)
#define _FE_2(_CALL,x,...) _CALL(x) _FE_1(_CALL,__VA_ARGS__)
#define _FE_3(_CALL,x,...) _CALL(x) _FE_2(_CALL,__VA_ARGS__)
#define _FE_4(_CALL,x,...) _CALL(x) _FE_3(_CALL,__VA_ARGS__)
#define _FE_5(_CALL,x,...) _CALL(x) _FE_4(_CALL,__VA_ARGS__)
#define FOR_EACH_MACRO(MACRO,...) _NTH_ARG(dummy,##__VA_ARGS__,_FE_5,_FE_4,_FE_3,_FE_2,_FE_1,_FE_0)(MACRO,##__VA_ARGS__)
#define out(x) #x" = "<<x<<"; "
#define debug(...) std::cerr<<"Line "<<__LINE__<<": "<<FOR_EACH_MACRO(out,__VA_ARGS__)<<std::endl
#endif

namespace {
#define sz(x) int(x.size())
#define all(a) (a).begin(),(a).end()
using ll = long long; 
}

using namespace std;

void solve() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;

    vector<vector<pair<int, int>>> adj(n + 1);
    vector<int> degree(n + 1, 0);

    for (int i = 0; i < m; i++) {
        int u, v, c;
        cin >> u >> v >> c;
        adj[u].push_back({v, c});
        adj[v].push_back({u, c});
        degree[u]++, degree[v]++;
    }

    const int B = sqrt(m) + 1;
    vector<int> heavyNodes;
    vector<int> heavyId(n + 1, -1);

    for (int i = 1; i <= n; i++) {
        if (degree[i] > B) {
            heavyId[i] = (int)heavyNodes.size();
            heavyNodes.push_back(i);
        }
        sort(adj[i].begin(), adj[i].end());
    }

    int H = heavyNodes.size();
    vector<unordered_map<int, int>> heavyEdgeMap(H);

    for (int i = 0; i < H; i++) {
        int v = heavyNodes[i];
        heavyEdgeMap[i].reserve(adj[v].size() * 2 + 1);
        for (auto &e : adj[v]) {
            heavyEdgeMap[i][e.first] = e.second;
        }
    }

    vector<vector<ll>> heavySum(H, vector<ll>(H, 0));
 
    for (int i = 0; i < H; i++) {
        for (auto &e : heavyEdgeMap[i]) {
            int z = e.first;
            int cap_i = e.second;
            for (int j = i + 1; j < H; j++) {
                auto it = heavyEdgeMap[j].find(z);
                if (it != heavyEdgeMap[j].end()) {
                    heavySum[i][j] += min<ll>(cap_i, it->second);
                }
            }
        }
    }

    for (int i = 0; i < H; i++) {
        for (int j = i + 1; j < H; j++) {
            heavySum[j][i] = heavySum[i][j];
        }
    }

    while (q--) {
        int x, y;
        cin >> x >> y;

        if (x == y) {
            cout << 0 << "\n";
            continue;
        }

        ll ans = 0;
 
        auto it = lower_bound(adj[x].begin(), adj[x].end(), make_pair(y, -1));
        if (it != adj[x].end() && it->first == y) {
            ans += 2LL * it->second;
        }

        if (heavyId[x] != -1 && heavyId[y] != -1) {
            ans += heavySum[heavyId[x]][heavyId[y]];
        }
        else if (heavyId[x] != -1) {
            int hx = heavyId[x];
            for (auto &e : adj[y]) {
                int z = e.first, cap_y = e.second;
                auto it2 = heavyEdgeMap[hx].find(z);
                if (it2 != heavyEdgeMap[hx].end()) {
                    ans += min<ll>(it2->second, cap_y);
                }
            }
        }
        else if (heavyId[y] != -1) {
            int hy = heavyId[y];
            for (auto &e : adj[x]) {
                int z = e.first, cap_x = e.second;
                auto it2 = heavyEdgeMap[hy].find(z);
                if (it2 != heavyEdgeMap[hy].end()) {
                    ans += min<ll>(it2->second, cap_x);
                }
            }
        }
        else {
            if (degree[x] > degree[y]) swap(x, y);
            for (auto &e : adj[x]) {
                int z = e.first, cap_x = e.second;
                auto jt = lower_bound(adj[y].begin(), adj[y].end(), make_pair(z, -1));
                if (jt != adj[y].end() && jt->first == z) {
                    ans += min(cap_x, jt->second);
                }
            }
        }

        cout << ans << "\n";
    }
}
signed main(){
    function<void(string)>f = [&](string t){
        if(fopen((t+".inp").c_str(),"r")){
            freopen((t+".inp").c_str(),"r",stdin);
            freopen((t+".out").c_str(),"w",stdout);
        }
    };f("");
    cin.tie(nullptr)->sync_with_stdio(false);
    solve();
    fprintf(stderr,"\n=====\nUsed: %.f ms\n",1000.0*clock()/CLOCKS_PER_SEC);
    return(0^0);
}
