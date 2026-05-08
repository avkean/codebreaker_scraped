#include <bits/stdc++.h> 
using namespace std; 

#define PII pair<int, int>
#define FI first
#define SE second

const int maxN = 6200, INF = 1e9 + 7; 
int n, m, st, en; 
vector<PII> adj[maxN + 5]; 

void dijkstra(int s, vector<int>& d, vector<int>& p){ 
    d.resize(n + 5, INF); 
    p.resize(n + 5, -1); 

    priority_queue<PII, vector<PII>, greater<PII>> pq; 

    d[s] = 0; 

    pq.push({0, s}); 

    while(!pq.empty()){ 
        auto [dist, v] = pq.top(); 
        pq.pop(); 

        if(dist != d[v]) continue; 

        for(auto[to, len] : adj[v]){ 
            if(d[v] + len < d[to]){ 
                d[to] = d[v] + len; 
                p[to] = v; 
                pq.push({d[to], to}); 
            }
        }
    }
}
signed main(){ 
    ios_base::sync_with_stdio(false); 
    cin.tie(0); 
    cout.tie(0); 

    cin >> n >> m >> st >> en; 
    for(int i = 1; i <= m; ++i){ 
        int u, v, w; 
        cin >> u >> v >> w; 
        adj[u].push_back({v, w}); 
        adj[v].push_back({u, w}); 
    } 

    vector<int> d, p; 
    dijkstra(st, d, p); 

    if(d[en] != INF){ 
        cout << d[en] << '\n'; 
    } else { 
        cout << -1 << '\n'; 
    }
}