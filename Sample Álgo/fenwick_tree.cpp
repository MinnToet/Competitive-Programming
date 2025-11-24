// fenwick_tree.cpp
#include <bits/stdc++.h>
using namespace std;

// 🧩 Giải thích:
// Fenwick Tree cho phép:
// - Cập nhật 1 phần tử O(log n)
// - Tính tổng prefix O(log n)
// Ứng dụng: bài toán range sum, inversion count, frequency table.

struct Fenwick {
    int n; vector<long long> bit;
    Fenwick(int n): n(n), bit(n + 1, 0) {}
    void update(int i, long long val) {
        for (; i <= n; i += i & -i) bit[i] += val;
    }
    long long sum(int i) {
        long long res = 0;
        for (; i > 0; i -= i & -i) res += bit[i];
        return res;
    }
    long long rangeSum(int l, int r) { return sum(r) - sum(l - 1); }
};

int main() {
    Fenwick fw(5);
    fw.update(1, 5);
    fw.update(2, 3);
    fw.update(5, 7);
    cout << fw.rangeSum(1, 5); // 15
}
