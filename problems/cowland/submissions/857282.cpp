#include <bits/stdc++.h>
using namespace std;

#define int long long
#define INF 1e18

struct Node {
    Node *lc, *rc; // left child and right child
    int s, e, m, val;

    Node(int a, int b) : s(a), e(b) {
        if (s == e) {
            val = 0;
            return;
        }
        m = (s + e) / 2;
        lc = new Node(s, m);
        rc = new Node(m + 1, e);
        val = lc->val ^ rc->val;
    }

    int query(int l, int r) {
        if (l > e || r < s) return 0;
        if (l <= s && e <= r) return val;
        return lc->query(l, r) ^ rc->query(l, r);
    }

    void update(int p, int v) {
        if (s == e) {
            val = v;
            return;
        }
        if (p <= m) lc->update(p, v);
        else rc->update(p, v);
        val = lc->val ^ rc->val;
    }
} *seg;

int n;
vector<vector<int>> adj;
vector<int> e, par, depth, sz, tin, hp;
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

int hld_query(int u, int v) {
    int ans = 0;
    while (hp[u] != hp[v]) {
        if (depth[hp[u]] > depth[hp[v]]) swap(u, v);
        ans ^= seg->query(tin[hp[v]], tin[v]);
        v = par[hp[v]];
    }
    if (depth[u] > depth[v]) swap(u, v);
    ans ^= seg->query(tin[u], tin[v]);
    return ans;
}

void solve() {
    int q;
    cin >> n >> q;
    e.resize(n);
    adj.resize(n);
    par.resize(n, -1);
    depth.resize(n);
    sz.resize(n);
    tin.resize(n);
    hp.resize(n);

    for (int i = 0; i < n; i++) cin >> e[i];
    for (int i = 1; i < n; i++) {
        int u, v; cin >> u >> v; u--, v--;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    dfs_sz(0);
    dfs_hld(0);

    seg = new Node(0, n - 1);
    for (int u = 0; u < n; u++) seg->update(tin[u], e[u]);

    while (q--) {
        int qt; cin >> qt;
        if (qt == 1) {
            int u, x; cin >> u >> x; u--;
            seg->update(tin[u], x);
        } else {
            int u, v; cin >> u >> v; u--, v--;
            cout << hld_query(u, v) << "\n";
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
