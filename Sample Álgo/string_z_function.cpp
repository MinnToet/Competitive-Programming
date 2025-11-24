#include <bits/stdc++.h>
using namespace std;

/*
🧠 Z-function
--------------
Z[i] = độ dài lớn nhất của prefix s[0..] trùng với s[i..]

💡 Ứng dụng:
 - Tìm pattern bằng cách nối "pattern + '$' + text"
 - Dò từ điển con trùng prefix
 - So khớp xâu nhiều mẫu

⏱️ O(n)
*/

vector<int> Z_function(const string &s) {
    int n = s.size();
    vector<int> Z(n);
    int l = 0, r = 0;
    for (int i = 1; i < n; i++) {
        if (i <= r) Z[i] = min(r - i + 1, Z[i - l]);
        while (i + Z[i] < n && s[Z[i]] == s[i + Z[i]]) Z[i]++;
        if (i + Z[i] - 1 > r) l = i, r = i + Z[i] - 1;
    }
    return Z;
}

int main() {
    string s = "aabxaabxcaabxaabxay";
    auto Z = Z_function(s);

    cout << "Z-array: ";
    for (int x : Z) cout << x << " ";
    cout << "\n";
}
