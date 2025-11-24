/*
  ordered_set_pbds.cpp
  Mô tả:
    - Ví dụ sử dụng GNU PBDS order-statistics tree (cần g++ hỗ trợ).
    - Hỗ trợ: find_by_order(k) (k-th 0-based), order_of_key(x) (số phần tử < x).
    - Ứng dụng: k-th element, rank queries.
  Lưu ý:
    - Compile: g++ -std=gnu++17 file.cpp
*/
#include <bits/stdc++.h>
using namespace std;
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;

template <class T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ordered_set<int> os;
    int n; if (!(cin >> n)) return 0;
    while (n--) {
        int t, x; cin >> t >> x;
        if (t == 1) { os.insert(x); }            // insert x
        else if (t == 2) { os.erase(x); }        // erase x
        else if (t == 3) {                       // order_of_key
            cout << os.order_of_key(x) << '\n';
        } else if (t == 4) {                     // find_by_order
            if (x >= 0 && x < (int)os.size()) cout << *os.find_by_order(x) << '\n';
            else cout << "invalid\n";
        }
    }
    return 0;
}
