#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#define ll long long
#define ull unsigned long long
#define ld long double
#define pll pair<ll, ll>
#define pii pair<int, int>
#define coutpair(p) cout << p.first << " " << p.second << "|"

template<class T> using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
template<class T> using ordered_multiset = tree<T, null_type, less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>;

const ll INF = 1e15;

pair<ll, pll> edges[500005];
ll par[500005], sz[500005];
ll find(ll x){
    if (par[x] == x) return x;
    else{ 
        par[x] = find(par[x]);
        return par[x];
    }
}
bool same(ll x, ll y){ return find(x) == find(y);}
void join(ll x, ll y){
    x = find(x);
    y = find(y);
    if (x != y){
        if (sz[x] < sz[y]) swap(x, y);
        par[y] = x;
        sz[x] += sz[y];
    }
}

vector<pll> adj[500005];
int col[500005];
ll mx = 0;
void dfs(int cur, int par){
    col[cur] = !col[par];
    for (auto [x, w] : adj[cur]){
        if (x != par && col[x] == -1) dfs(x, cur);
    }
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    ll n, m; cin >> n >> m;
    for (int i=0; i<=n; i++) par[i] = i, sz[i] = 1;
    for (int i=0; i<m; i++){
        ll u, v, w; cin >> u >> v >> w;
        edges[i] = {w, {u, v}};
    }
    sort(edges, edges+m);

    for (int i=0; i<m; i++){
        auto [w, p] = edges[i];
        auto [u, v] = p;
        if (!same(u, v)){
            join(u, v);
            adj[u].push_back({v, w});
            adj[v].push_back({u, w}); 
        }
    }

    for (int i=1; i<=n; i++){
        ll cur = INF;
        for (auto [x, w] : adj[i]) cur = min(cur, w);
        mx = max(mx, cur);
    }

    memset(col, -1, sizeof(col)); col[0] = 0;
    dfs(1, 0);

    cout << mx << "\n";
    for (int i=1; i<=n; i++){
        if (!col[i]) cout << "B";
        else cout << "D";
    }
    
    return 0;
}