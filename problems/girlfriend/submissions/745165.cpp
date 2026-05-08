#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp> 
#include <ext/pb_ds/tree_policy.hpp> 

using namespace std;
using namespace __gnu_pbds; 

#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#define ll long long
#define ull unsigned long long
#define llll __int128
#define ld long double
#define pll pair<ll, ll>
#define pii pair<int, int>
#define coutpair(p) cout << p.first << " " << p.second << "|"

template<class T> using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
template<class T> using ordered_multiset = tree<T, null_type, less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>;

const ll INF = 1e18;

ll n, e, s, d;
vector<pll> adj[100005], rev_adj[100005];

int color[100005];
bool incyc[100005];
int par[100005];
void cycle_dfs(ll x){
    color[x] = 1;
    
    for (auto [t, v] : adj[x]){
        if (color[v] == 0){
            par[v] = x;
            cycle_dfs(v);
        }
        else if (color[v] == 1){
            ll cur = x;
            incyc[cur] = true;
            
            while (cur != v && cur != -1){
                cur = par[cur];
                incyc[cur] = true;
            }
        }
    }
    
    color[x] = 2;
}

bool reachable[100005];
void mark_dfs(ll x){
    reachable[x] = true;
    for (auto [t, v] : rev_adj[x]){
        if (!reachable[v]) mark_dfs(v);
    }
}

pair<vector<ll>, ll> calcpath(ll st, ll end){
    ll indeg[100005]; memset(indeg, 0, sizeof(indeg));
    for (int i=0; i<n; i++){
        for (auto [t, v] : adj[i]) indeg[v]++;
    }
    
    queue<ll> q;
    ll dist[100005];
    for (int i=0; i<=n; i++) dist[i] = -INF;
    dist[st] = 0;
    
    for (int i=0; i<n; i++){
        if (indeg[i] == 0) q.push(i);
    }
    
    vector<ll> topo;
    while (!q.empty()){
        ll u = q.front(); q.pop();
        topo.push_back(u);
        
        for (auto [t, v] : adj[u]){
            indeg[v]--;
            if (indeg[v] == 0) q.push(v);
        }
    }
    
    ll prev[100005];
    for (int i=0; i<n; i++) prev[i] = -1;
    for (int u : topo){
        if (dist[u] != -INF){
            for (auto [t, v] : adj[u]){
                if (dist[v] < dist[u]+t){
                    dist[v] = dist[u]+t;
                    prev[v] = u;
                }
            }
        }
    }
    
    vector<ll> path;
    if (dist[end] == -INF) return {path, -INF};
    
    // Reconstruct path and calculate actual sum
    ll res = 0;
    for (int cur = end; cur != st; cur = prev[cur]){
        path.push_back(cur);
        // Find the edge weight from prev[cur] to cur
        for (auto [t, v] : adj[prev[cur]]){
            if (v == cur){
                res += t;
                break;
            }
        }
    }
    path.push_back(st);
    reverse(path.begin(), path.end());
    
    return {path, res};
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    cin >> n >> e >> s >> d;
    for (int i=0; i<e; i++){
        ll a, b, t; cin >> a >> b >> t;
        adj[a].push_back({t, b});
        rev_adj[b].push_back({t, a});
    }

    cycle_dfs(s); mark_dfs(d);
    for (int i=0; i<n; i++){
        if (reachable[i] && incyc[i]){
            cout << -2;
            return 0;
        }
    }

    auto [path, ans] = calcpath(s, d);
    if (path.empty()){
        cout << -1;
        return 0;
    }

    cout << ans;

    return 0;
}