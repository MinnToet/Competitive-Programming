// #include <bits/stdc++.h>
// using namespace std;
// #define ll long long 
// const int MAXN = 1000; 

// //Bài 1
// // nguồn công thức: https://en.wikipedia.org/wiki/Shoelace_formula 
// int main(){
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);

//     ll x[MAXN], y[MAXN];
//     int n; cin >> n; 
//     for (int i = 0; i < n; i++) cin >> x[i] >> y[i];

//     ll area = 0;
//     for (int i = 0; i < n; i++)
//     {
//         int j = (i + 1) % n; 
//         area += x[i] * y[j] - x[j] * y[i]; 
//     }
//     cout << (ll) abs(area);
// }


// #include <bits/stdc++.h>
// using namespace std;
// const int MOD = 1000000007LL;

// //Bai 2
// long long pow(long long a, long long b) {
//     a %= MOD;
//     if (a < 0) a += MOD;
//     if (a == 0 && b == 0) return 1;
//     long long res = 1;
//     while (b > 0) {
//         if (b & 1) res = (res * a) % MOD;
//         a = (a * a) % MOD;
//         b >>= 1;
//     }
//     return res;
// }

// int main() {
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);
//     int n; cin >> n;
//     while (n--) {
//         long long a, b;
//         cin >> a >> b;
//         cout << pow(a, b) << '\n';
//     }
//     return 0;
// }


// #include <iostream>
// using namespace std;
// #define ll long long
// const int MOD = 1e9 + 7;
// const int TWO_MOD_INV = 500000004; // nghịch đảo modulo

// //sum of divisors 
 
// long long sum(long long start, long long end) {
//     return ((((end - start + 1) % MOD) * ((start + end) % MOD) % MOD) * TWO_MOD_INV % MOD);
// }

// int main() {
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);

//     ll n; cin >> n;

//     ll total = 0;
//     ll d_d = 1;
//     while (d_d <= n) {
//         long long t_d = n / d_d;  
//         long long c = n / t_d;

//         total = (total + t_d * sum(d_d, c)) % MOD;
//         d_d = c + 1;
//     }

//     cout << total << endl;
// }


//Bài Throwing Dice 
/*
#include <bits/stdc++.h>
#define ll long long int
using namespace std;

// Function to find the number of ways to construct the
// sum N
ll solve(ll N)
{
    ll mod = 1e9 + 7;

    // dp[] array such that dp[i] stores the number of ways
    // to construct sum = i
    ll dp[N + 1] = {};

    // Initialize dp[0] = 1 as there is only 1 way to
    // construct sum = 0, that is to not throw any dice at
    // all
    dp[0] = 1;

    // Iterate over all possible sums from 1 to N
    for (int i = 1; i <= N; i++) {
        // Iterate over all the possible values of the last die, that is from 1 to 6
        for (int j = 1; j <= 6 && j <= i; j++) {
            dp[i] = (dp[i] + (dp[i - j])) % mod;
        }
    }
    // Return the number of ways to construct sum = N
    return dp[N];
}
int main()
{
    // Sample Input
    int n; cin >> n;

    cout << solve(n) << "\n";
}
*/

/*
#include <bits/stdc++.h>
using namespace std;
#define ll long long
const int MOD = 1e9 + 7;

struct Mat {
    ll a[6][6]{};
    Mat operator*(const Mat &o) const {
        Mat r;
        for (int i = 0; i < 6; i++)
            for (int j = 0; j < 6; j++)
                for (int k = 0; k < 6; k++)
                    r.a[i][j] = (r.a[i][j] + a[i][k] * o.a[k][j]) % MOD;
        return r;
    }
};

Mat power(Mat base, ll n) {
    Mat res;
    for (int i = 0; i < 6; i++) res.a[i][i] = 1;
    while (n) {
        if (n & 1) res = res * base;
        base = base * base;
        n >>= 1;
    }
    return res;
}

int main() {
    ll n; cin >> n;
    if (n <= 0) return cout << 0, 0;

    Mat A;
    for (int j = 0; j < 6; j++) A.a[0][j] = 1;
    for (int i = 1; i < 6; i++) A.a[i][i-1] = 1;

    cout << power(A, n).a[0][0] % MOD;
}

*/

#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    long long x, y;
    long long A = -4e18, B = 4e18, C = -4e18, D = 4e18;

    for (int i = 0; i < n; i++) {
        cin >> x >> y;
        long long s1 = x + y;
        long long s2 = x - y;
        A = max(A, s1);
        B = min(B, s1);
        C = max(C, s2);
        D = min(D, s2);
        cout << max(A - B, C - D) << "\n";
    }
}
