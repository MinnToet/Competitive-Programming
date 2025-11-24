/*
  recursion_backtracking_example.cpp
  Mô tả:
    - Ví dụ quay lui: sinh tất cả hoán vị của 1..n (backtracking).
    - Giải thích: tại mỗi bước chọn 1 số chưa dùng, đệ quy, sau đó undo (backtrack).
    - Thời gian: O(n!) (sinh tất cả hoán vị).
  Input:
    n (n <= 9 khuyến nghị vì n! tăng rất nhanh)
*/
#include <bits/stdc++.h>
using namespace std;

void backtrack(int n, vector<int>& perm, vector<int>& used) {
    if ((int)perm.size() == n) {
        for (int x : perm) cout << x << ' ';
        cout << '\n';
        return;
    }
    for (int i = 1; i <= n; ++i) if (!used[i]) {
        used[i] = 1;
        perm.push_back(i);
        backtrack(n, perm, used);
        perm.pop_back();
        used[i] = 0;
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; if (!(cin >> n)) return 0;
    vector<int> perm; perm.reserve(n);
    vector<int> used(n+1, 0);
    backtrack(n, perm, used);
    return 0;
}
