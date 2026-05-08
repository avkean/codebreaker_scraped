#include <bits/stdc++.h>
using namespace std;

#define int long long
#define INF 1e18

struct Node {
    Node *lc, *rc; // left child and right child
    int s, e, m, val, lazy;

    Node(int a, int b) : s(a), e(b) {
        lazy = 0;
        if (s == e) {
            val = 0;
            return;
        }
        m = (s + e) / 2;
        lc = new Node(s, m);
        rc = new Node(m + 1, e);
        val = lc->val + rc->val;
    }

    void propagate() {
        if (lazy == 0) return;
        lc->val += lazy * (m - s + 1);
        lc->lazy += lazy;
        rc->val += lazy * (e - m);
        rc->lazy += lazy;
        lazy = 0;
    }

    int query(int l, int r) {
        if (l > e || r < s) return 0;
        if (l <= s && e <= r) return val;
        propagate();
        return lc->query(l, r) + rc->query(l, r);
    }

    void update(int l, int r, int v) {
        if (l > e || r < s) return;
        if (l <= s && e <= r) {
            val += v * (e - s + 1);
            lazy += v;
            return;
        }
        propagate();
        lc->update(l, r, v);
        rc->update(l, r, v);
        val = lc->val + rc->val;
    }
} *seg;

int n;
vector<vector<int>> adj;
vector<int> par, depth, sz, tin, hp;
int timer = 0;

void dfs_sz(int u, int p = -1) {
    sz[u] = 1;
    if (adj[u].size() >= 2 && adj[u][0] == p) {
        swap(adj[u][0], adj[u][1]);
    }
    // the first node in the adj will be the heavy edge
    for (int &v : adj[u]) {
        if (v == p) continue;
        par[v] = u;
        depth[v] = depth[u] + 1;
        dfs_sz(v, u);
        sz[u] += sz[v];
        if (sz[v] > sz[adj[u][0]]) {
            swap(v, adj[u][0]);
        }
    }
}

void dfs_hld(int u, int p = -1) {
    tin[u] = timer++;
    for (int v : adj[u]) {
        if (v == p) continue;
        // hp[v] = highest node on heavy chain through v
        hp[v] = (v == adj[u][0] ? hp[u] : v);
        dfs_hld(v, u);
    }
}

void hld_update(int u, int v, int x) {
    while (hp[u] != hp[v]) {
        if (depth[hp[u]] > depth[hp[v]]) swap(u, v);
        seg->update(tin[hp[v]], tin[v], x);
        v = par[hp[v]];
    }
    if (depth[u] > depth[v]) swap(u, v);
    if (tin[u] + 1 <= tin[v]) seg->update(tin[u] + 1, tin[v], x);
}

int hld_query(int u, int v) {
    int ans = 0;
    while (hp[u] != hp[v]) {
        if (depth[hp[u]] > depth[hp[v]]) swap(u, v);
        ans += seg->query(tin[hp[v]], tin[v]);
        v = par[hp[v]];
    }
    if (depth[u] > depth[v]) swap(u, v);
    if (tin[u] + 1 <= tin[v]) ans += seg->query(tin[u] + 1, tin[v]);
    return ans;
}

void solve() {
    int q;
    cin >> n >> q;
    adj.resize(n);
    par.resize(n, -1);
    depth.resize(n);
    sz.resize(n);
    tin.resize(n);
    hp.resize(n);
    for (int i = 1; i < n; i++) {
        int u, v; cin >> u >> v; u--, v--;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    dfs_sz(0);
    dfs_hld(0);

    seg = new Node(0, n - 1);

    while (q--) {
        char qt; cin >> qt;
        int a, b; cin >> a >> b; a--, b--;
        if (qt == 'P') {
            hld_update(a, b, 1);
        } else {
            cout << hld_query(a, b) << "\n";
        }
    }
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    solve();
    return 0;
}
