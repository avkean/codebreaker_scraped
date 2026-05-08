#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int MAXN = 100005;
const int LOG = 17;

// DSU for Kruskal
int par[MAXN];
int find(int x) { return par[x] == x ? x : par[x] = find(par[x]); }
bool unite(int a, int b) {
    a = find(a); b = find(b);
    if (a == b) return false;
    par[a] = b; return true;
}

// Tree structure for LCA
vector<pair<int,ll>> adj[MAXN]; // {neighbour, edge weight}
int depth[MAXN];
int up[MAXN][LOG];       // binary lifting: 2^k-th ancestor
ll  maxW[MAXN][LOG];     // max edge weight on path to 2^k-th ancestor

void dfs(int u, int p, int d) {
    depth[u] = d;
    for (auto [v, w] : adj[u]) {
        if (v == p) continue;
        up[v][0] = u;
        maxW[v][0] = w;
        for (int k = 1; k < LOG; k++) {
            up[v][k]  = up[up[v][k-1]][k-1];
            maxW[v][k] = max(maxW[v][k-1], maxW[up[v][k-1]][k-1]);
        }
        dfs(v, u, d+1);
    }
}

ll query(int u, int v) {
    ll ans = 0;
    // Bring to same depth
    if (depth[u] < depth[v]) swap(u, v);
    int diff = depth[u] - depth[v];
    for (int k = 0; k < LOG; k++)
        if ((diff >> k) & 1) {
            ans = max(ans, maxW[u][k]);
            u = up[u][k];
        }
    if (u == v) return ans;
    // Lift both together until LCA
    for (int k = LOG-1; k >= 0; k--)
        if (up[u][k] != up[v][k]) {
            ans = max(ans, max(maxW[u][k], maxW[v][k]));
            u = up[u][k];
            v = up[v][k];
        }
    ans = max(ans, max(maxW[u][0], maxW[v][0]));
    return ans;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int N, E, Q;
    cin >> N >> E >> Q;
    
    vector<tuple<ll,int,int>> edges(E);
    for (int i = 0; i < E; i++) {
        int a, b; ll w;
        cin >> a >> b >> w;
        edges[i] = {w, a, b};
    }
    
    // Kruskal's MST
    sort(edges.begin(), edges.end());
    for (int i = 0; i < N; i++) par[i] = i;
    
    for (auto [w, a, b] : edges) {
        if (unite(a, b)) {
            adj[a].push_back({b, w});
            adj[b].push_back({a, w});
        }
    }
    
    // Build LCA table (root at 0)
    up[0][0] = 0;
    maxW[0][0] = 0;
    for (int k = 1; k < LOG; k++) {
        up[0][k] = 0;
        maxW[0][k] = 0;
    }
    dfs(0, -1, 0);
    
    for (int i = 0; i < Q; i++) {
        int s, d;
        cin >> s >> d;
        cout << query(s, d) << "\n";
    }
    
    return 0;
}