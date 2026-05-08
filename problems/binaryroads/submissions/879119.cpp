#include <bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    
    int n, e;
    cin >> n >> e;
    
    // adj[u] = list of (v, weight)
    vector<vector<pair<int,int>>> adj(n);
    for(int i = 0; i < e; i++){
        int a, b, v;
        cin >> a >> b >> v;
        adj[a].push_back({b, v});
        adj[b].push_back({a, v});
    }
    
    // dist[node][val] = shortest distance
    vector<array<int,2>> dist(n, {-1,-1});
    
    deque<pair<int,int>> q; // (node, val)
    
    // start with both val=0 and val=1 at node 0
    dist[0][0] = 0; q.push_back({0, 0});
    dist[0][1] = 0; q.push_back({0, 1});
    
    while(!q.empty()){
        auto [u, val] = q.front(); q.pop_front();
        int d = dist[u][val];
        
        for(auto [w, ev] : adj[u]){
            if(ev != val) continue; // can only traverse matching edge
            int nval = 1 - val;
            if(dist[w][nval] == -1){
                dist[w][nval] = d + 1;
                q.push_back({w, nval});
            }
        }
    }
    
    int ans = -1;
    if(dist[n-1][0] != -1) ans = dist[n-1][0];
    if(dist[n-1][1] != -1){
        if(ans == -1) ans = dist[n-1][1];
        else ans = min(ans, dist[n-1][1]);
    }
    
    cout << ans << '\n';
}