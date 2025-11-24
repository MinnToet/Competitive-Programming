/*
  unordered_map_hash.cpp
  Mô tả:
    - Ví dụ sử dụng hash table (unordered_map) trong C++.
    - Ứng dụng: đếm tần suất, two-sum, coordinate compression alternative.
  Lưu ý:
    - unordered_map trung bình O(1) nhưng có thể tệ trong trường hợp hash collision.
    - Trong thi đấu, dùng custom hash (splitmix64) để tránh hack.
*/
#include <bits/stdc++.h>
using namespace std;

// custom hash (to reduce hack risk in contests)
struct chash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }
    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; if (!(cin >> n)) return 0;
    unordered_map<long long,int,chash> cnt;
    for (int i=0;i<n;i++){
        long long x; cin >> x;
        cnt[x]++;
    }
    // in tần suất các key theo tăng dần key (chuyển sang vector rồi sort)
    vector<pair<long long,int>> v(cnt.begin(), cnt.end());
    sort(v.begin(), v.end());
    for (auto &p : v) cout << p.first << " -> " << p.second << '\n';
    return 0;
}
