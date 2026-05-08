#include<bits/stdc++.h>
using namespace std;

constexpr int MAXN = 5e4+50;
constexpr int LOG = 20;
constexpr int INF = 1e9+10;

using ii = pair<int,int>;

int n;

int tin[MAXN], tout[MAXN], dep[MAXN];
int timer = 0;
vector<vector<ii>> adj(MAXN);
vector<vector<int>> adj2(MAXN);

vector<vector<int>> up(MAXN, vector<int>(LOG, -1));

struct LCA {
    int n,lg; std::vector<std::vector<int>> g,up; std::vector<int> dep,tin,tout; int tim;
    LCA(const std::vector<std::vector<int>>& adj,int root=0) { build(adj,root); }
    LCA() : n(0),lg(0),tim(0) {}
    void build(const std::vector<std::vector<int>>& adj,int root=0) {
        g=adj; n=(int)g.size(); lg=1; while ((1<<lg) <= n) lg++; tim=0;
        up.assign(lg,std::vector<int>(n,-1)); dep.assign(n,0); tin.assign(n,0); tout.assign(n,0);
        dfs(root,root);
    }
    void dfs(int u,int p) {
        tin[u]=tim++; up[0][u]=p;
        for (int j=1;j<lg;j++) up[j][u]=up[j-1][u]==-1? -1: up[j-1][up[j-1][u]];
        for (int v : g[u]) if (v!=p) { dep[v]=dep[u]+1; dfs(v,u); }
        tout[u]=tim-1;
    }
    bool check(int u,int v) const { return tin[u]<=tin[v] && tout[v]<=tout[u]; } // u is ancestor of v?
    int query(int u,int v) const {
        if (check(u,v)) return u; if (check(v,u)) return v;
        if (dep[u]>dep[v]) std::swap(u,v);
        for (int j=lg-1;j>=0;j--) if (up[j][u]!=-1 && !check(up[j][u],v)) u=up[j][u];
        return up[0][u];
    }
    int kth_parent(int u, int k) { for (int j=0;j<lg && u!=-1;j++) if (k>>j&1) u=up[j][u]; return u; }
    int query(int u, int v, int r) { return (query(u, v) ^ query(r, u) ^ query(r, v)); }
    int dist(int u, int v) { int w=query(u,v); return dep[u] + dep[v] - dep[w] * 2; }
    bool is_on_path(int u, int v, int x) { // x is on path u<->v?
        int w = query(u,v); return (check(x,u) && check(w,x)) || (check(x,v) && check(w,x));
    }
};


void dfs(int u, int p = -1, int depth = 0) {
    tin[u] = timer; timer++;
    dep[u] = depth;
    for (int k = 1; k < LOG; k++) {
        int par = up[u][k-1];
        if (par != -1) {
            up[u][k] = up[par][k-1];
        }
        else break;
    }

    for (auto [v,w] : adj[u]) {
        if (v==p) continue;
        up[v][0] = u;
        dfs(v, u, depth + w);
    }

    tout[u] = timer-1;
}


inline int dist(int u, int v, LCA &lca) {
    int w = lca.query(u, v);
    return dep[u]+dep[v]-2*dep[w];
}

signed main() {
    cin>>n;
    for (int i = 0;i<n-1;i++) {
        int u,v,w;cin>>u>>v>>w;
        adj[u].push_back({v,w});
        adj2[u].push_back(v);
        adj[v].push_back({u,w});
        adj2[v].push_back(u);
    }

    LCA lca(adj2);
    dfs(0);

    int q;cin>>q;
    for (int i = 0; i < q; i++) {
        constexpr int M = 5;
        vector<ii> query(M); // {tin, u}
        for (int i = 0; i < M; i++) {
            int u; cin >> u;
            query[i] = {tin[u], u};
        }

        sort(query.begin(), query.end());
        int ans = 0;
        for (int i = 0; i < M; i++) {
            int u = query[i].second, v = (i<M-1) ? query[i+1].second : query[0].second;
            ans += dist(u,v,lca);
        }
        ans/=2;
        cout<<ans<<"\n";
    }
}
