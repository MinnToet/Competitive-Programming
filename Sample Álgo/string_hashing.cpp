#include <bits/stdc++.h>
using namespace std;

/*
💡 Rolling Hash (Hash đa thức)
-----------------------------
Hash(xâu) = s[0]*p^0 + s[1]*p^1 + ... mod M

🎯 Dùng để:
 - So sánh chuỗi con nhanh
 - Phát hiện xâu trùng lặp
 - Làm cơ sở cho thuật toán Rabin-Karp

⚙️ Gợi ý:
 - Dùng base = 131 hoặc 137, mod = 1e9+7 hoặc 1e9+9
*/

struct StringHash {
    const long long base = 131, mod = 1e9 + 7;
    vector<long long> h, p;
    StringHash(const string &s) {
        int n = s.size();
        h.assign(n+1, 0);
        p.assign(n+1, 1);
        for (int i = 0; i < n; i++) {
            h[i+1] = (h[i]*base + s[i]) % mod;
            p[i+1] = (p[i]*base) % mod;
        }
    }
    long long get(int l, int r) {
        long long res = (h[r] - h[l]*p[r-l]) % mod;
        if (res < 0) res += mod;
        return res;
    }
};

int main() {
    string s = "banana";
    StringHash hs(s);
    cout << (hs.get(0, 3) == hs.get(3, 6) ? "same" : "different") << "\n";
    // "ban" vs "ana" -> different
}
