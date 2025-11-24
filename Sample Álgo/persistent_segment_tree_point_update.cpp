/*
  persistent_segment_tree_point_update.cpp
  Mô tả:
    - Persistent segment tree (point update, range sum query).
    - Mỗi lần update tạo 1 phiên bản mới (sharing nodes). Truy vấn trên phiên bản bất kỳ.
    - Ứng dụng: trả lời truy vấn "sum on [l,r] in version t".
  Phức tạp:
    - build O(n), update O(log n) (tạo O(log n) node mới), query O(log n).
  Input demo:
    n q
    a1 ... an
    q dòng:
      type ...
      type 1 pos val : tạo phiên bản mới từ phiên bản cur (update pos = val) -> push version
      type 2 ver l r  : query sum [l,r] trên phiên bản ver (0-based versions; version 0 is initial)
*/
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Node {
    ll val;
    Node *l, *r;
    Node(ll v=0): val(v), l(nullptr), r(nullptr) {}
    Node(Node* L, Node* R): l(L), r(R), val( (L?L->val:0) + (R?R->val:0) ) {}
};

Node* build(int tl, int tr, const vector<ll>& a){
    if (tl == tr) return new Node(a[tl]);
    int tm = (tl+tr)>>1;
    return new Node(build(tl,tm,a), build(tm+1,tr,a));
}

Node* update(Node* cur, int tl, int tr, int pos, ll val){
    if (tl == tr) return new Node(val);
    int tm = (tl+tr)>>1;
    if (pos <= tm) return new Node(update(cur->l, tl, tm, pos, val), cur->r);
    else return new Node(cur->l, update(cur->r, tm+1, tr, pos, val));
}

ll query(Node* cur, int tl, int tr, int l, int r){
    if (r < tl || tr < l) return 0;
    if (l <= tl && tr <= r) return cur->val;
    int tm = (tl+tr)>>1;
    return query(cur->l, tl, tm, l, r) + query(cur->r, tm+1, tr, l, r);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,q; if (!(cin >> n >> q)) return 0;
    vector<ll> a(n+1);
    for (int i=1;i<=n;i++) cin >> a[i];
    Node* root0 = build(1,n,a);
    vector<Node*> versions;
    versions.push_back(root0);
    while (q--){
        int type; cin >> type;
        if (type == 1) {
            int pos; ll val; cin >> pos >> val;
            Node* newroot = update(versions.back(), 1, n, pos, val);
            versions.push_back(newroot);
            cout << "created version " << (versions.size()-1) << '\n';
        } else if (type == 2) {
            int ver,l,r; cin >> ver >> l >> r;
            cout << query(versions[ver], 1, n, l, r) << '\n';
        }
    }
    return 0;
}
