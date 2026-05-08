#include <bits/stdc++.h> 
using namespace std; 
#define int long long
#define FI first
#define SE second
#define PII pair<int, int>
const int maxN = 2e5; 
int n, e, k; 
vector<pair<int, int>> adj[maxN + 5]; 
bool vis[maxN + 5]; 
int dist[maxN + 5]; 

void dfs(int u, int val){ 
    // cerr << "DFS " << u << endl; 
    vis[u] = true; 
    if(u == n) return; 
    for(PII xx : adj[u]){
        int v = xx.FI, w = xx.SE;  
        if(w <= val){ 
            // cerr << "From " << u << " go to " << v << endl; 
            if(!vis[v]) dfs(v, val); 
            dist[u] = min(dist[u], dist[v] + 1); 
        } 
    }
    // cerr << "dist_" << u << ": " << dist[u] << endl; 
}
bool check(int x){ 
    // cerr << "\nCheck " << x << endl; 
    fill(vis + 1, vis + n + 1, false); 
    fill(dist + 1, dist + n + 1, n + 5); 
    dist[n] = 0; 
    dfs(1, x); 
    // for(int i = 1; i <= n; ++i){ 
    //     cerr << dist[i] << ' '; 
    // } 
    // cerr << endl; 
    return ((dist[1] <= k)); 
}
signed main(){ 
    ios_base::sync_with_stdio(false); 
    cin.tie(0); 
    cout.tie(0); 

    cin >> n >> e >> k; 
    int mx_w = 0; 
    for(int i = 1; i <= e; ++i){ 
        int u, v, w; 
        cin >> u >> v >> w; 
        adj[u].push_back({v, w}); 
        adj[v].push_back({u, w}); 
        mx_w = max(mx_w, w);
    } 

    int l = 0, r = mx_w; 
    int ans = -1; 
    while(l <= r){ 
        int mid = (l + r)/2; 
        if(check(mid)){ 
            ans = mid; 
            r = mid - 1; 
        } else { 
            l = mid + 1; 
        }
    }

    cout << ans << '\n'; 
}