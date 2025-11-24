#include <bits/stdc++.h>
using namespace std;

struct Query {
    int l, r, id;
    bool operator<(const Query& other) const {
        int block = l / 450;
        int block2 = other.l / 450;
        if (block == block2) return (block & 1) ? r > other.r : r < other.r;
        return block < block2;
    }
};

int main() {
    int n = 6;
    vector<int> a = {1, 1, 2, 1, 3, 4};
    vector<Query> q = {{1,3,0}, {2,4,1}, {1,6,2}};
    sort(q.begin(), q.end());

    vector<int> cnt(100000, 0);
    int curL = 1, curR = 0, distinct = 0;
    vector<int> ans(q.size());

    auto add = [&](int x){ if (++cnt[x] == 1) distinct++; };
    auto remove = [&](int x){ if (--cnt[x] == 0) distinct--; };

    for (auto qu : q) {
        while (curL > qu.l) add(a[--curL]);
        while (curR < qu.r) add(a[++curR]);
        while (curL < qu.l) remove(a[curL++]);
        while (curR > qu.r) remove(a[curR--]);
        ans[qu.id] = distinct;
    }

    for (int x : ans) cout << x << "\n"; // 2 2 4
}
