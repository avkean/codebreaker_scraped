#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MOD = 1e9 + 7;

struct Lazy {
    ll x = 0, y = 0; // x = increment per step, y = starting value
    bool active = false;
};

struct SegmentTree {
    int n;
    vector<ll> sum;
    vector<Lazy> lazy;

    SegmentTree(int _n) : n(_n) {
        sum.assign(4*n, 0);
        lazy.assign(4*n, Lazy());
    }

    // Apply lazy update to node [s,e]
    void apply(int node, int s, int e, ll x, ll y) {
        ll len = e - s + 1;
        ll add = ((len * y) % MOD + ((len*(len-1)/2) % MOD * x) % MOD) % MOD;
        sum[node] = (sum[node] + add) % MOD;
        if(s != e) {
            lazy[node].x = (lazy[node].x + x) % MOD;
            lazy[node].y = (lazy[node].y + y) % MOD;
            lazy[node].active = true;
        }
    }

    void propagate(int node, int s, int e) {
        if(!lazy[node].active) return;
        int m = (s+e)/2;
        int left_len = m - s + 1;

        // Left child
        apply(2*node, s, m, lazy[node].x, lazy[node].y);

        // Right child: shift y by left_len * x
        ll newY = (lazy[node].y + lazy[node].x * left_len % MOD) % MOD;
        apply(2*node+1, m+1, e, lazy[node].x, newY);

        // Clear current lazy
        lazy[node].x = lazy[node].y = 0;
        lazy[node].active = false;
    }

    void update(int node, int s, int e, int l, int r, ll x, ll y) {
        if(r < s || e < l) return;
        if(l <= s && e <= r) {
            int start_shift = s - l;
            ll newY = (y + x * start_shift % MOD) % MOD;
            apply(node, s, e, x, newY);
            return;
        }
        propagate(node, s, e);
        int m = (s+e)/2;
        update(2*node, s, m, l, r, x, y);
        update(2*node+1, m+1, e, l, r, x, y);
        sum[node] = (sum[2*node] + sum[2*node+1]) % MOD;
    }

    ll query(int node, int s, int e, int l, int r) {
        if(r < s || e < l) return 0;
        if(l <= s && e <= r) return sum[node];
        propagate(node, s, e);
        int m = (s+e)/2;
        return (query(2*node, s, m, l, r) + query(2*node+1, m+1, e, l, r)) % MOD;
    }

    void update(int l, int r, ll x, ll y) { update(1, 1, n, l, r, x, y); }
    ll query(int l, int r) { return query(1, 1, n, l, r); }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n,q;
    cin >> n >> q;

    SegmentTree st(n);

    while(q--) {
        int t;
        cin >> t;
        if(t == 1) {
            int l,r; ll x,y;
            cin >> l >> r >> x >> y;
            st.update(l,r,x%MOD,y%MOD);
        } else {
            int l,r;
            cin >> l >> r;
            cout << st.query(l,r) << "\n";
        }
    }

    return 0;
}
