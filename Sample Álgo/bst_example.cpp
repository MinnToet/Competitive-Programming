// bst_example.cpp
#include <bits/stdc++.h>
using namespace std;

// 🧩 Giải thích:
// BST là cây nhị phân thỏa mãn:
// - Mọi node bên trái < node hiện tại < mọi node bên phải
// Ứng dụng: lưu trữ tập hợp có thứ tự, tìm kiếm, xóa, chèn.

struct Node {
    int key;
    Node *left, *right;
    Node(int k) : key(k), left(nullptr), right(nullptr) {}
};

Node* insert(Node* root, int key) {
    if (!root) return new Node(key);
    if (key < root->key) root->left = insert(root->left, key);
    else if (key > root->key) root->right = insert(root->right, key);
    return root;
}

void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}

int main() {
    Node* root = nullptr;
    root = insert(root, 5);
    root = insert(root, 3);
    root = insert(root, 7);
    inorder(root); // 3 5 7
}
