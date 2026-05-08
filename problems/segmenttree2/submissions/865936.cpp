#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXNODES = 8000000;
const int N_MAX = 1e9;

struct Node {
    ll sum, lazy;
    int left, right;
} tree[MAXNODES];

int cnt = 0;

int newNode() {
    cnt++;
    tree[cnt] = {0, 0, 0, 0};
    return cnt;
}

void pushDown(int node, int l, int r) {
    if (!tree[node].lazy) return;
    int mid = (ll)(l + r) / 2;
    
    if (!tree[node].left)  tree[node].left  = newNode();
    if (!tree[node].right) tree[node].right = newNode();
    
    int L = tree[node].left, R = tree[node].right;
    ll lz = tree[node].lazy;
    
    tree[L].sum  += lz * (mid - l + 1);
    tree[L].lazy += lz;
    tree[R].sum  += lz * (r - mid);
    tree[R].lazy += lz;
    
    tree[node].lazy = 0;
}

void update(int node, int l, int r, int ql, int qr, ll k) {
    if (ql <= l && r <= qr) {
        tree[node].sum  += k * (r - l + 1);
        tree[node].lazy += k;
        return;
    }
    pushDown(node, l, r);
    int mid = (ll)(l + r) / 2;
    if (ql <= mid) {
        if (!tree[node].left) tree[node].left = newNode();
        update(tree[node].left, l, mid, ql, qr, k);
    }
    if (qr > mid) {
        if (!tree[node].right) tree[node].right = newNode();
        update(tree[node].right, mid + 1, r, ql, qr, k);
    }
    ll L = tree[node].left  ? tree[tree[node].left].sum  : 0;
    ll R = tree[node].right ? tree[tree[node].right].sum : 0;
    tree[node].sum = L + R;
}

ll query(int node, int l, int r, int ql, int qr) {
    if (!node) return 0;
    if (ql <= l && r <= qr) return tree[node].sum;
    pushDown(node, l, r);
    int mid = (ll)(l + r) / 2;
    ll res = 0;
    if (ql <= mid) res += query(tree[node].left,  l,     mid, ql, qr);
    if (qr > mid)  res += query(tree[node].right, mid+1, r,   ql, qr);
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, q;
    cin >> n >> q;
    
    int root = newNode();
    
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int l, r; ll k;
            cin >> l >> r >> k;
            update(root, 1, N_MAX, l, r, k);
        } else {
            int l, r;
            cin >> l >> r;
            cout << query(root, 1, N_MAX, l, r) << '\n';
        }
    }
    return 0;
}