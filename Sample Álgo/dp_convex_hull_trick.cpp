// dp_convex_hull_trick.cpp
#include <bits/stdc++.h>
using namespace std;

/*
🧩 Vấn đề:
  - Dạng DP: dp[i] = min_{j < i}(dp[j] + b[j]*a[i])
  - Khi b[j] giảm dần và a[i] tăng dần, có thể dùng Convex Hull Trick.

🔍 Ý tưởng:
  - Xem mỗi j như 1 đường thẳng: y = b[j]*x + dp[j].
  - Khi x = a[i], cần tìm đường có giá trị nhỏ nhất.
  - Duy trì tập hợp các đoạn (hull) và tìm min bằng binary search hoặc deque.

⏱️ Độ phức tạp:
  O(n)
*/

struct Line {
    long long m, c;
    double xLeft;
    bool isQuery;
    Line(long long _m=0, long long _c=0) : m(_m), c(_c), xLeft(-1e18), isQuery(false) {}
    long long value(long long x) const { return m*x + c; }
    double intersectX(const Line& other) const {
        return (double)(other.c - c) / (m - other.m);
    }
};

struct Hull {
    deque<Line> hull;
    bool bad(const Line& a, const Line& b, const Line& c) {
        return a.intersectX(c) <= a.intersectX(b);
    }
    void addLine(long long m, long long c) {
        Line l(m, c);
        while (hull.size() >= 2 && bad(hull[hull.size()-2], hull.back(), l))
            hull.pop_back();
        hull.push_back(l);
    }
    long long query(long long x) {
        while (hull.size() >= 2 && hull[0].value(x) >= hull[1].value(x))
            hull.pop_front();
        return hull[0].value(x);
    }
};

int main() {
    vector<long long> a = {1,2,3,4,5};
    vector<long long> b = {5,4,3,2,1};
    int n = a.size();
    vector<long long> dp(n);
    Hull H;
    H.addLine(b[0], dp[0]);
    for (int i = 1; i < n; i++) {
        dp[i] = H.query(a[i]);
        H.addLine(b[i], dp[i]);
    }
    cout << dp[n-1];
}
