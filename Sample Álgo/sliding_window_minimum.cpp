#include <bits/stdc++.h>
using namespace std;

// Thuật toán: Duy trì deque các chỉ số mà giá trị tương ứng tăng dần.
// Mỗi bước ta loại bỏ chỉ số cũ hơn i - k và giữ deque tăng.

vector<int> sliding_minimum(const vector<int>& a, int k) {
    deque<int> dq;
    vector<int> res;
    for (int i = 0; i < (int)a.size(); i++) {
        while (!dq.empty() && a[dq.back()] >= a[i]) dq.pop_back();
        dq.push_back(i);
        if (dq.front() <= i - k) dq.pop_front();
        if (i >= k - 1) res.push_back(a[dq.front()]);
    }
    return res;
}

int main() {
    vector<int> a = {1, 3, -1, -3, 5, 3, 6, 7};
    int k = 3;
    auto res = sliding_minimum(a, k);
    for (int x : res) cout << x << " "; // -1 -3 -3 -3 3 3
    cout << "\n";
}
