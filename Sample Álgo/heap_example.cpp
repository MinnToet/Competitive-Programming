// heap_example.cpp
#include <bits/stdc++.h>
using namespace std;

// 🧩 Giải thích:
// Heap (Priority Queue) là cấu trúc dữ liệu giúp lấy phần tử lớn nhất / nhỏ nhất nhanh (O(log n)).
// Ứng dụng: Dijkstra, sắp xếp, xử lý luồng dữ liệu.

int main() {
    priority_queue<int> pq; // max-heap
    pq.push(10);
    pq.push(5);
    pq.push(20);

    cout << pq.top() << "\n"; // 20 (lớn nhất)
    pq.pop();
    cout << pq.top() << "\n"; // 10

    // Min-heap dùng trick:
    priority_queue<int, vector<int>, greater<int>> minpq;
    minpq.push(10); minpq.push(3); minpq.push(8);
    cout << minpq.top(); // 3
}
