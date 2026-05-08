#include <bits/stdc++.h>
#define int long long
using namespace std;

const int maxn = 1e5 + 6, inf = 1e18;
// store dists in og between centroids;
vector<vector<int>> adj, dist;
vector<int> ans, rem, sz, parct, maxlvl;

int dfs(int u, int par){
    sz[u] = 1;
    for (int v: adj[u]) {
        if (v == par || rem[v]) continue;
        sz[u] += dfs(v, u);
    }
    return sz[u];
}

int findCent(int u, int par, int treesz){
    for (int v: adj[u]) {
        if (v == par || rem[v]) continue;
        if (sz[v] * 2 > treesz) return findCent(v, u, treesz);
    }
    return u;
}

void calcDist(int u, int p, int d, int lvl){
    dist[u][lvl] = d;
    maxlvl[u] = lvl;

    for (int v : adj[u]){
        if (v == p || rem[v]) continue;
        calcDist(v, u, d + 1, lvl);
    }
}

void build(int u, int par, int lvl){
    int treesz = dfs(u, par);
    int c = findCent(u, par, treesz);

    parct[c] = par;
    calcDist(c, par, 0, lvl);
    rem[c] = true;

    for (int u : adj[c]) {
        if (!rem[u]) {
            build(u, c, lvl+1);
        }
    }

}

void init(int n){
    dist.assign(n+5, vector<int>(22, 0));
    ans.assign(n+5, inf);
    rem.assign(n+5, 0);
    maxlvl.assign(n+5, 0);
    sz.assign(n+5, 0);
    parct.assign(n+5, 0);

    build(1, -1, 0);
}

int query(int u){
    int ret = inf;
    int lvl = maxlvl[u];
    int par = u;
    for (; lvl >= 0; lvl--){
        ret = min(ret, ans[par] + dist[u][lvl]);
        par = parct[par];
    }
    return ret;
}

void update(int u){
    int lvl = maxlvl[u];
    int par = u;
    for (; lvl >= 0; lvl--){
        ans[par] = min(ans[par], dist[u][lvl]);
        par = parct[par];
    }
}

signed main(){
    int n, m;
    cin >> n >> m;
    adj.assign(n+5, vector<int>());
    for (int i = 0; i < n-1; i++){
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    init(n);

    update(1);

    // query
    while(m--){
        int ti, x;
        cin >> ti >> x;
        if (ti == 1){
            update(x);
        }
        else{
            cout << query(x) << endl;
        }
    }
}