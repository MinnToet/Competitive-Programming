#include <bits/stdc++.h>
using namespace std;

struct SparseTable {
    vector<vector<int>> st;
    vector<int> log;
    int n;

    SparseTable(const vector<int>& a) {
        n = a.size();
        log.resize(n + 1);
        for (int i = 2; i <= n; i++) log[i] = log[i/2] + 1;
        int K = log[n] + 1;
        st.assign(K, vector<int>(n));
        st[0] = a;
        for (int k = 1; k < K; k++)
            for (int i = 0; i + (1 << k) <= n; i++)
                st[k][i] = min(st[k-1][i], st[k-1][i + (1 << (k-1))]);
    }

    int query(int L, int R) {
        int j = log[R - L + 1];
        return min(st[j][L], st[j][R - (1 << j) + 1]);
    }
};

int main() {
    vector<int> a = {1, 3, 2, 7, 9, 11};
    SparseTable st(a);
    cout << st.query(1, 4) << "\n"; // min(3,2,7,9) = 2
}
