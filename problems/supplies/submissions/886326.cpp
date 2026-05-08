#include <bits/stdc++.h>
#define int long long
using namespace std;

const int INF=1e18;

vector<int> dijkstra(int start,vector<vector<pair<int,int>>> &adj){
    int n=adj.size();
    vector<int> dist(n,INF);
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<>> pq;
    dist[start]=0;
    pq.push({0,start});
    while (!pq.empty()){
        auto [d,u]=pq.top(); pq.pop();
        if (d>dist[u]) continue;
        for (auto [v,w]:adj[u]){
            if (dist[v]>d+w){
                dist[v]=d+w;
                pq.push({dist[v],v});
            }
        }
    }
    return dist;
}

signed main() {
    int N,E,H,T; cin >> N >> E >> H >> T;
    vector<vector<pair<int,int>>> adj(N);
    for (int i=0;i<E;i++){
        int A,B,C; cin >> A >> B >> C;
        adj[A].push_back({B,C});
    }
    vector<int> d1=dijkstra(H,adj);
    vector<int> d2=dijkstra(T,adj);
    if (d1[T]==INF or d2[H]==INF) cout << -1;
    else cout << d1[T]+d2[H];
}