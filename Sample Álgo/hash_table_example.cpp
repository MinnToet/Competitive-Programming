// hash_table_example.cpp
#include <bits/stdc++.h>
using namespace std;

// 🧩 Giải thích:
// Hash table ánh xạ khóa → giá trị, hỗ trợ O(1) trung bình.
// Trong C++: unordered_map, unordered_set.

int main() {
    unordered_map<string, int> mp;
    mp["Alice"] = 23;
    mp["Bob"] = 19;

    if (mp.count("Alice"))
        cout << "Alice is " << mp["Alice"] << " years old\n";

    for (auto &p : mp)
        cout << p.first << ": " << p.second << "\n";
}
