#include <bits/stdc++.h>
using namespace std;

const int MAXN = 500005;
long long tree[4 * MAXN];
int n;

void build(vector<long long>& d, int node, int l, int r) {
    if (l == r) { tree[node] = d[l]; return; }
    int mid = (l + r) / 2;
    build(d, 2*node, l, mid);
    build(d, 2*node+1, mid+1, r);
    tree[node] = max(tree[2*node], tree[2*node+1]);
}

void update(int node, int l, int r, int pos, long long val) {
    if (l == r) { tree[node] = val; return; }
    int mid = (l + r) / 2;
    if (pos <= mid) update(2*node, l, mid, pos, val);
    else update(2*node+1, mid+1, r, pos, val);
    tree[node] = max(tree[2*node], tree[2*node+1]);
}

long long query(int node, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return tree[node];
    int mid = (l + r) / 2;
    long long res = LLONG_MIN;
    if (ql <= mid) res = max(res, query(2*node, l, mid, ql, qr));
    if (qr > mid)  res = max(res, query(2*node+1, mid+1, r, ql, qr));
    return res;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int m;
    cin >> n >> m;
    
    vector<long long> d(n);
    for (int i = 0; i < n; i++) cin >> d[i];
    
    build(d, 1, 0, n-1);
    
    while (m--) {
        int t; cin >> t;
        if (t == 0) {
            int a, b; cin >> a >> b;
            cout << query(1, 0, n-1, a, b) << "\n";
        } else {
            int x; long long y; cin >> x >> y;
            update(1, 0, n-1, x, y);
        }
    }
    
    return 0;
}