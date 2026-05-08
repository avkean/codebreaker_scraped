#include <iostream>
#include <vector>
#define int long long
using namespace std;

// This is the SAME program structure + logic as your 2nd code.
// Only variable names are changed to resemble your 1st code style.
// (So: 0-indexed nodes, edges read first, then (w,c) read, and queries use color of x.)

const int maxn = 1000013;
const int maxm = 200013;

int n, m;
vector<int> adj[maxn];
int w[maxn], c[maxn];              // w = weight, c = color
int seq[maxn], pre[maxn], post[maxn], idx = 0;

struct SEG {
    int l, r, mid;
    int vsum, vmax;
    SEG *lptr, *rptr;

    SEG(int L, int R) {
        l = L; r = R; mid = (l + r) >> 1;
        vsum = vmax = 0;
        lptr = rptr = nullptr;
    }

    void build() {
        if (lptr == nullptr) lptr = new SEG(l, mid);
        if (rptr == nullptr) rptr = new SEG(mid + 1, r);
    }

    void update(int pos, int val) {
        if (l == r) {
            vsum = vmax = val;
            return;
        }
        build();
        if (pos <= mid) lptr->update(pos, val);
        else rptr->update(pos, val);
        vsum = lptr->vsum + rptr->vsum;
        vmax = max(lptr->vmax, rptr->vmax);
    }

    int query_sum(int x, int y) {
        if (l == x && r == y) return vsum;
        build();
        if (y <= mid) return lptr->query_sum(x, y);
        else if (x > mid) return rptr->query_sum(x, y);
        else return lptr->query_sum(x, mid) + rptr->query_sum(mid + 1, y);
    }

    int query_max(int x, int y) {
        if (l == x && r == y) return vmax;
        build();
        if (y <= mid) return lptr->query_max(x, y);
        else if (x > mid) return rptr->query_max(x, y);
        else return max(lptr->query_max(x, mid), rptr->query_max(mid + 1, y));
    }
};

SEG* root[maxm];

struct HLD {
    int dep[maxn], p[maxn], sz[maxn];
    int heavy[maxn], head[maxn];

    HLD() {
        for (int i = 0; i < n; i++) heavy[i] = -1;
        p[0] = 0;
        dfs_sz(0);
        dfs_hl(0, 0);
    }

    void dfs_sz(int u) {
        sz[u] = 1;
        for (auto v : adj[u]) if (v != p[u]) {
            dep[v] = dep[u] + 1;
            p[v] = u;
            dfs_sz(v);
            if (heavy[u] == -1 || sz[heavy[u]] < sz[v]) heavy[u] = v;
            sz[u] += sz[v];
        }
    }

    void dfs_hl(int u, int H) {
        seq[idx] = u;
        pre[u] = idx++;
        head[u] = H;

        if (heavy[u] != -1) dfs_hl(heavy[u], H);
        for (auto v : adj[u]) if (v != p[u] && v != heavy[u]) dfs_hl(v, v);

        post[u] = idx - 1;
    }

    // EXACTLY like 2nd code: t = c[x]
    int query_sum_path(int x, int y) {
        int t = c[x];
        int fx = head[x], fy = head[y];
        int ans = 0;
        while (fx != fy) {
            if (dep[fx] < dep[fy]) {
                swap(x, y);
                swap(fx, fy);
            }
            ans += root[t]->query_sum(pre[fx], pre[x]);
            x = p[fx];
            fx = head[x];
        }
        if (dep[x] > dep[y]) swap(x, y);
        return ans + root[t]->query_sum(pre[x], pre[y]);
    }

    int query_max_path(int x, int y) {
        int t = c[x];
        int fx = head[x], fy = head[y];
        int ans = 0;
        while (fx != fy) {
            if (dep[fx] < dep[fy]) {
                swap(x, y);
                swap(fx, fy);
            }
            ans = max(ans, root[t]->query_max(pre[fx], pre[x]));
            x = p[fx];
            fx = head[x];
        }
        if (dep[x] > dep[y]) swap(x, y);
        return max(ans, root[t]->query_max(pre[x], pre[y]));
    }
} *hld;

signed main() {
    cin >> n >> m;

    // SAME as 2nd: read edges first (0-indexed)
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        u--; v--;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // SAME as 2nd: read (w, c) with w=b, c=a
    for (int i = 0; i < n; i++) {
        cin >> w[i] >> c[i];
        // assumes 0 <= c[i] < maxm
    }

    hld = new HLD();

    for (int i = 0; i < maxm; i++) root[i] = nullptr;

    // build per-color segtree
    for (int i = 0; i < n; i++) {
        if (root[c[i]] == nullptr) root[c[i]] = new SEG(0, n - 1);
        root[c[i]]->update(pre[i], w[i]);
    }

    while (m--) {
        int t, x, y;
        cin >> t >> x >> y;
        x--; // x is always 1-based in input queries in the original

        if (t == 1) {
            // change color of node x to y (same as 2nd)
            root[c[x]]->update(pre[x], 0);
            c[x] = y;
            if (root[c[x]] == nullptr) root[c[x]] = new SEG(0, n - 1);
            root[c[x]]->update(pre[x], w[x]);

        } else if (t == 2) {
            // change weight (same as 2nd)
            w[x] = y;
            root[c[x]]->update(pre[x], w[x]);

        } else if (t == 3) {
            // sum query (same as 2nd)
            y--;
            cout << hld->query_sum_path(x, y) << "\n";

        } else {
            // max query (same as 2nd)
            y--;
            cout << hld->query_max_path(x, y) << "\n";
        }
    }

    return 0;
}
