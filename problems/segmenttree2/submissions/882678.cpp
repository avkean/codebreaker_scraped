#include <iostream>
#include <vector>

using namespace std;

typedef long long ll;

// Using a slightly more compact Node to save memory
struct Node {
    ll sum;
    ll lazy;
    int l, r;
    Node() : sum(0), lazy(0), l(-1), r(-1) {}
};

// 8 million nodes is safer for 10^5 queries with range updates
const int MAX_NODES = 8000000;
Node tree[MAX_NODES];
int node_count = 1;

// Function to get or create a child node
int get_l(int v) {
    if (tree[v].l == -1) tree[v].l = node_count++;
    return tree[v].l;
}

int get_r(int v) {
    if (tree[v].r == -1) tree[v].r = node_count++;
    return tree[v].r;
}

void push(int v, int tl, int tr) {
    if (tree[v].lazy != 0) {
        int tm = tl + (tr - tl) / 2;
        int left = get_l(v);
        int right = get_r(v);
        
        tree[left].sum += (ll)(tm - tl + 1) * tree[v].lazy;
        tree[left].lazy += tree[v].lazy;
        
        tree[right].sum += (ll)(tr - tm) * tree[v].lazy;
        tree[right].lazy += tree[v].lazy;
        
        tree[v].lazy = 0;
    }
}

void update(int v, int tl, int tr, int l, int r, int k) {
    if (l > r) return;
    if (l == tl && r == tr) {
        tree[v].sum += (ll)(tr - tl + 1) * k;
        tree[v].lazy += k;
        return;
    }
    push(v, tl, tr);
    int tm = tl + (tr - tl) / 2;
    update(get_l(v), tl, tm, l, min(r, tm), k);
    update(get_r(v), tm + 1, tr, max(l, tm + 1), r, k);
    tree[v].sum = tree[tree[v].l].sum + tree[tree[v].r].sum;
}

ll query(int v, int tl, int tr, int l, int r) {
    if (l > r || v == -1) return 0;
    if (l == tl && r == tr) return tree[v].sum;
    push(v, tl, tr);
    int tm = tl + (tr - tl) / 2;
    return query(tree[v].l, tl, tm, l, min(r, tm)) + 
           query(tree[v].r, tm + 1, tr, max(l, tm + 1), r);
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, q;
    cin >> n >> q;

    // Use the actual constraint 10^9 for the range
    int root_range = 1000000000;

    while (q--) {
        int t;
        cin >> t;
        if (t == 1) {
            int l, r, k;
            cin >> l >> r >> k;
            update(0, 1, root_range, l, r, k);
        } else {
            int l, r;
            cin >> l >> r;
            cout << query(0, 1, root_range, l, r) << "\n";
        }
    }
    return 0;
}
