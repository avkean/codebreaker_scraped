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

typedef tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update> ordered_set;
typedef tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update> ordered_multiset;

pair<ll, pll> edges[5000005];
ll par[5000005], sz[5000005];
ll find(ll x){
    if (par[x] == x) return x;
    else{ 
        par[x] = find(par[x]);
        return par[x];
    }
}
bool same(ll x, ll y){ return find(x) == find(y);}
void join(int x, int y){
    x = find(x);
    y = find(y);
    if (x != y){
        if (sz[x] < sz[y]) swap(x, y);
        par[y] = x;
        sz[x] += sz[y];
    }
}

vector<pll> adj[500005];
ll dist[500005];
void dfs(ll cur, ll par){
    for (auto [x, w] : adj[cur]){
        if (x != par){
            dist[x] = min(dist[cur], w);
            dfs(x, cur);
        }
    }
}

int main(){
    ios_base::sync_with_stdio(0); 
    cin.tie(0); 
    cout.tie(0);

    ll v, e, q; cin >> v >> e >> q;
    for (int i=1; i<=v; i++) par[i] = i, sz[i] = 1;
    for (int i=0; i<e; i++){ 
        ll v1, v2, q; cin >> v1 >> v2 >> q;
        edges[i] = {q, {v1, v2}};
    }
    sort(edges, edges+e, greater<pair<ll, pll>>());

    for (int i=0; i<e; i++){
        auto [w, p] = edges[i];
        auto [u, v] = p;
        if (!same(u, v)){
            join(u, v);
            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
        }
    }
    dist[1] = LLONG_MAX;
    dfs(1, 1);

    for (int i=0; i<q; i++){
        ll x; cin >> x;
        cout << dist[x] << "\n";
    }

    return 0;
}