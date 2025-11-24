#include <bits/stdc++.h>
using namespace std;

/*
🔍 Thuật toán KMP (Knuth–Morris–Pratt)
------------------------------------
💡 Mục tiêu: tìm tất cả vị trí xuất hiện của pattern `p` trong text `s`.
🧠 Ý tưởng chính:
    - Tiền xử lý `lps[]`: longest prefix-suffix cho pattern.
    - Khi mismatch, ta không cần quay lại đầu pattern mà nhảy theo lps.

⏱️ Độ phức tạp:
    - Tiền xử lý: O(m)
    - Tìm kiếm: O(n)
*/

vector<int> buildLPS(const string &p) {
    int m = p.size();
    vector<int> lps(m, 0);
    int len = 0;
    for (int i = 1; i < m; ) {
        if (p[i] == p[len]) lps[i++] = ++len;
        else if (len != 0) len = lps[len-1];
        else lps[i++] = 0;
    }
    return lps;
}

vector<int> KMP(const string &s, const string &p) {
    vector<int> lps = buildLPS(p), res;
    int n = s.size(), m = p.size(), j = 0;

    for (int i = 0; i < n; i++) {
        // Khi trùng ký tự, tăng cả i và j
        if (s[i] == p[j]) j++;
        else if (j > 0) { j = lps[j-1]; i--; } // mismatch → quay lại theo lps

        if (j == m) {
            res.push_back(i - m + 1); // lưu vị trí bắt đầu
            j = lps[j-1]; // tiếp tục tìm tiếp
        }
    }
    return res;
}

int main() {
    string text = "ababcabcabababd";
    string pattern = "ababd";

    auto matches = KMP(text, pattern);
    cout << "Pattern found at positions: ";
    for (int x : matches) cout << x << " ";
    cout << "\n";

    // 👉 Output: Pattern found at positions: 10
}
