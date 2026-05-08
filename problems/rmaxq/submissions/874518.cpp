#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
long long tree[4*MAXN], lazy[4*MAXN];
int n;

void build(int node, int l, int r, int arr[]) {
    lazy[node] = 0;
    if (l == r) { tree[node] = arr[l]; return; }
    int mid = (l+r)/2;
    build(2*node, l, mid, arr);
    build(2*node+1, mid+1, r, arr);
    tree[node] = max(tree[2*node], tree[2*node+1]);
}

void push_down(int node) {
    if (lazy[node]) {
        tree[2*node]   += lazy[node];
        lazy[2*node]   += lazy[node];
        tree[2*node+1] += lazy[node];
        lazy[2*node+1] += lazy[node];
        lazy[node] = 0;
    }
}

void update(int node, int l, int r, int ql, int qr, long long val) {
    if (qr < l || r < ql) return;
    if (ql <= l && r <= qr) { tree[node] += val; lazy[node] += val; return; }
    push_down(node);
    int mid = (l+r)/2;
    update(2*node, l, mid, ql, qr, val);
    update(2*node+1, mid+1, r, ql, qr, val);
    tree[node] = max(tree[2*node], tree[2*node+1]);
}

long long query(int node, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) return LLONG_MIN;
    if (ql <= l && r <= qr) return tree[node];
    push_down(node);
    int mid = (l+r)/2;
    return max(query(2*node, l, mid, ql, qr),
               query(2*node+1, mid+1, r, ql, qr));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    cin >> n;
    int arr[MAXN];
    for (int i = 0; i < n; i++) cin >> arr[i];
    build(1, 0, n-1, arr);
    
    int m; cin >> m;
    while (m--) {
        int t; cin >> t;
        if (t == 0) {
            int x, y; cin >> x >> y;
            cout << query(1, 0, n-1, x, y) << '\n';
        } else {
            int a, b; long long c; cin >> a >> b >> c;
            update(1, 0, n-1, a, b, c);
        }
    }
}