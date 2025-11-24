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

using namespace std;

namespace {
    #define sz(x) int(x.size())
    #define all(a)  (a).begin(), (a).end()
    using ll = long long; 
    const ll mod = 1e9 + 7;
    ll mpow(ll a,ll b){ll r=1;for(;b;b>>=1,a=a*a%mod)if(b&1)r=r*a%mod;return r;}
    ll inv(ll a){return mpow(a,mod-2);}
    ll gcd(ll a,ll b){return b?gcd(b,a%b):a;}
    using u128=__uint128_t;
    ll mul(ll a,ll b,ll m){return (u128)a * b%m;}
    ll pw(ll a,ll b,ll m){ll r=1;for(;b;b>>=1,a=mul(a,a,m))if(b&1)r=mul(r,a,m);return r;}
    bool isPrime(ll n){
        if(n<2)return 0;
        for(ll p:{2,3,5,7,11,13,17,19,23,29,31,37})if(n%p==0)return n==p;
        ll d=n-1,s=0;while(!(d&1))d>>=1,++s;
        for(ll a:{2,325,9375,28178,450775,9780504,1795265022}){
            if(a%n==0)continue;
            ll x=pw(a,d,n);
            if(x==1||x==n-1)continue;
            bool c=0;
            for(int i=1;i<s;i++){x=mul(x,x,n);if(x==n-1){c=1;break;}}
            if(!c)return 0;
        }
        return 1;
    }
    ll f_rnd(ll n){return 2+rand()%(n-2);}
    ll rho(ll n){
        if(n%2==0)return 2;
        if(n%3==0)return 3;
        while(1){
            ll c=f_rnd(n),x=f_rnd(n),y=x,d=1;
            while(d==1){
                x=(mul(x,x,n)+c)%n;
                y=(mul(y,y,n)+c)%n; y=(mul(y,y,n)+c)%n;
                d=gcd(x>y?x-y:y-x,n);
            }
            if(d!=n)return d;
        }
    }
    void factor(ll n, std::vector<ll>& v){
        if(n==1)return;
        if(isPrime(n)){v.push_back(n);return;}
        ll d=rho(n);
        factor(d,v);factor(n/d,v);
    }
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    ll n; int k; cin >> n >> k;
    if(n==1){ cout << 1; return 0;}
    vector<ll> p; factor(n,p);
    map<ll,int> cnt; for(auto x:p)cnt[x]++;
    ll mx=0; for(auto &a:cnt)mx=max<ll>(mx,a.second);
    vector<ll> invv(mx+2); for(int i=1;i<=mx+1;i++)invv[i]=inv(i);
    ll ans=1;
    for(auto &a:cnt){
        ll pr=a.first,e=a.second;
        vector<ll> cur(e+1),nxt(e+1);cur[e]=1;
        for(int t=0;t<k;t++){
            ll s=0;
            for(int i=e;i>=0;i--){
                s=(s+cur[i]*invv[i+1])%mod;
                nxt[i]=s;
            }
            cur=nxt;
        }
        ll pw1=1,res=0;
        for(int i=0;i<=e;i++){
            if(i)pw1=pw1*pr%mod;
            res=(res+cur[i]*pw1)%mod;
        }
        ans=ans*res%mod;
    }
    cout<<ans;
}
