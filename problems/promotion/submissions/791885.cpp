#include <bits/stdc++.h>
using namespace std;

#define int long long
#define INF 9e18

struct FenwickTree {
    int n;
    vector<int> t;

    FenwickTree(int n) : n(n), t(n) {}

    int lsb(int x) {
        return x & -x;
    }

    void update(int p, int x) {
        while (p <= n) {
            t[p] += x;
            p += lsb(p);
        }
    }

    int query(int p) {
        int ans = 0;
        while (p > 0) {
            ans += t[p];
            p -= lsb(p);
        }
        return ans;
    }

    int query(int l, int r) {
        return query(r) - query(l - 1);
    }
};

int n;
vector<vector<int>> adj;
vector<int> depth, tin, tout, a, ans;
vector<pair<int, int>> val;
int timer = 0;

void dfs(int u, int p = -1) {
    tin[u] = ++timer;
    for (int v : adj[u]) {
        if (v == p) continue;
        depth[v] = depth[u] + 1;
        dfs(v, u);
    }
    tout[u] = timer;
}

void solve() {
    cin >> n;
    adj.resize(n + 1);
    depth.resize(n + 1); tin.resize(n + 1); tout.resize(n + 1);
    val.resize(n + 1); a.resize(n + 1); ans.resize(n + 1);
    for (int u = 1; u <= n; u++) {
        cin >> val[u].first; val[u].second = u;
    }
    for (int u = 2; u <= n; u++) {
        int v; cin >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    dfs(1);

    for (int u = 1; u <= n; u++) {
        a[tin[u]] = val[u].first;
        // cout << u << " " << tin[u] << " " << tout[u] << "\n";
    }

    FenwickTree ft(n + 1);
    sort(val.rbegin(), val.rend());
    for (auto [x, u] : val) {
        if (u == 0) continue;
        ans[u] = ft.query(tin[u], tout[u]);
        ft.update(tin[u], 1);
    }

    for (int u = 1; u <= n; u++) {
        cout << ans[u] << "\n";
    }
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    solve();
    return 0;
}
