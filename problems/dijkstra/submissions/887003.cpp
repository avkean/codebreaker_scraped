#include <bits/stdc++.h>
#define int long long
using namespace std;
const int INF = 1e18;

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int V,E; cin >> V >> E;
    vector<vector<pair<int,int>>> adj(V + 1);
    for (int i=0;i<E;i++){
        int x,y,w; cin >> x >> y >> w;
        adj[x].push_back({y,w});
        adj[y].push_back({x,w});
    }
    vector<int> dist(V+1,INF);
    dist[1]=0;
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<>> pq;
    pq.push({0,1});
    while (!pq.empty()){
        auto [d,u]=pq.top();
        pq.pop();
        if (d>dist[u]) continue;
        for (auto [v,w]:adj[u]) {
            if (dist[v]>dist[u]+w){
                dist[v]=dist[u]+w;
                pq.push({dist[v],v});
            }
        }
    }
    if (dist[V]==INF) cout << -1;
    else cout << dist[V];
}