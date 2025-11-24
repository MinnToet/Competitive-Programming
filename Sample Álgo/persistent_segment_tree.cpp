#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long val;
    Node *left, *right;
    Node(long long v=0): val(v), left(nullptr), right(nullptr) {}
};

struct PersistentSegTree {
    int n;
    vector<Node*> roots;

    Node* build(int l, int r, vector<int>& a) {
        Node* node = new Node();
        if (l == r) {
            node->val = a[l];
            return node;
        }
        int mid = (l + r) / 2;
        node->left = build(l, mid, a);
        node->right = build(mid+1, r, a);
        node->val = node->left->val + node->right->val;
        return node;
    }

    Node* update(Node* prev, int l, int r, int pos, int val) {
        Node* node = new Node(*prev);
        if (l == r) {
            node->val = val;
            return node;
        }
        int mid = (l + r) / 2;
        if (pos <= mid)
            node->left = update(prev->left, l, mid, pos, val);
        else
            node->right = update(prev->right, mid+1, r, pos, val);
        node->val = node->left->val + node->right->val;
        return node;
    }

    long long query(Node* node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return node->val;
        int mid = (l + r) / 2;
        return query(node->left, l, mid, ql, qr)
             + query(node->right, mid+1, r, ql, qr);
    }
};

int main() {
    vector<int> a = {1, 2, 3, 4, 5};
    int n = a.size();
    PersistentSegTree pst;
    Node* root = pst.build(0, n-1, a);
    Node* ver2 = pst.update(root, 0, n-1, 2, 10);
    cout << pst.query(root, 0, n-1, 0, 4) << "\n";  // 15
    cout << pst.query(ver2, 0, n-1, 0, 4) << "\n";  // 22
}
