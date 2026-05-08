#include <bits/stdc++.h>
using namespace std;

#define all(a) a.begin(), a.end()

typedef long long ll;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef vector<vi> vvi;

struct BIT {
    int n;
    vll bit;

    void init(int _n) {
        n = _n;
        bit.assign(n + 1, 0);
    }

    void add(int idx, ll val) {
        // idx is 0-indexed externally
        for (++idx; idx <= n; idx += idx & -idx) bit[idx] += val;
    }

    ll sumPrefix(int idx) const {
        ll res = 0;
        for (++idx; idx > 0; idx -= idx & -idx) res += bit[idx];
        return res;
    }

    ll rangeSum(int l, int r) const {
        if (l > r) return 0;
        return sumPrefix(r) - (l ? sumPrefix(l - 1) : 0);
    }
};

struct UFDS {
    vi par;

    void init(int n) {
        par.resize(n);
        iota(all(par), 0);
    }

    int find(int x) {
        if (par[x] == x) return x;
        return par[x] = find(par[x]);
    }
};

struct Solver {
    int n, m, q;
    int tot, root, LOG;

    vll cityVal;      // current population of original cities [0..n-1]
    vi weight;        // redness of KRT nodes, 0 for leaves
    vvi adj;          // KRT edges: parent -> children

    vi L, R, leafPos;
    vvi up;
    BIT bit;
    int timer;

    Solver(int _n, int _m) : n(_n), m(_m) {
        int maxNodes = 2 * n;
        cityVal.assign(n, 0);
        weight.assign(maxNodes, 0);
        adj.assign(maxNodes, {});
        L.assign(maxNodes, -1);
        R.assign(maxNodes, -1);
        leafPos.assign(n, -1);
        tot = n;
        timer = 0;
    }

    void buildKRT(vector<array<int, 3>>& edges) {
        sort(all(edges)); // sort by redness
        UFDS dsu;
        dsu.init(2 * n);

        for (auto &e : edges) {
            int w = e[0], u = e[1], v = e[2];
            u = dsu.find(u);
            v = dsu.find(v);
            if (u == v) continue;

            int t = tot++;
            weight[t] = w;
            adj[t].push_back(u);
            adj[t].push_back(v);

            dsu.par[u] = dsu.par[v] = t;
            dsu.par[t] = t;
        }

        root = dsu.find(0);

        LOG = 1;
        while ((1 << LOG) <= tot) ++LOG;
        up.assign(LOG, vi(tot, -1));
    }

    void dfs(int u, int p) {
        up[0][u] = p;
        for (int j = 1; j < LOG; ++j) {
            if (up[j - 1][u] == -1) up[j][u] = -1;
            else up[j][u] = up[j - 1][up[j - 1][u]];
        }

        if (u < n) {
            leafPos[u] = timer;
            L[u] = R[u] = timer;
            ++timer;
            return;
        }

        int mn = (int)1e9, mx = -1;
        for (int v : adj[u]) {
            dfs(v, u);
            mn = min(mn, L[v]);
            mx = max(mx, R[v]);
        }
        L[u] = mn;
        R[u] = mx;
    }

    void buildBIT() {
        timer = 0;
        dfs(root, -1);

        bit.init(n);
        for (int i = 0; i < n; ++i) {
            bit.add(leafPos[i], cityVal[i]);
        }
    }

    ll nodeValue(int u) const {
        return bit.rangeSum(L[u], R[u]);
    }

    void updateCity(int u, ll delta) {
        cityVal[u] += delta;
        bit.add(leafPos[u], delta);
    }

    int queryAncestor(int x, ll k) const {
        if (nodeValue(x) >= k) return x;
        if (nodeValue(root) < k) return -1;

        int u = x;
        for (int j = LOG - 1; j >= 0; --j) {
            int a = up[j][u];
            if (a != -1 && nodeValue(a) < k) {
                u = a;
            }
        }
        return up[0][u];
    }

    int answer(int s, ll k) const {
        int u = queryAncestor(s, k);
        if (u == -1) return -1;
        if (u < n) return 0;
        return weight[u];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    Solver solver(N, M);

    for (int i = 0; i < N; ++i) cin >> solver.cityVal[i];

    vector<array<int, 3>> edges(M);
    for (int i = 0; i < M; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        edges[i] = {w, u, v};
    }

    solver.buildKRT(edges);
    solver.buildBIT();

    int Q;
    cin >> Q;
    while (Q--) {
        int s;
        ll p, k;
        cin >> s >> p >> k;

        solver.updateCity(s, p);   // persistent update
        cout << solver.answer(s, k) << '\n';
    }

    return 0;
}