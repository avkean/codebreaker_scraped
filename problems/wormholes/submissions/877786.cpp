#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, w;
    cin >> n >> w;
    
    vector<vector<pair<int,int>>> adj(n);
    
    // Consecutive planet edges
    for (int i = 0; i < n-1; i++) {
        adj[i].push_back({i+1, 1});
        adj[i+1].push_back({i, 1}); // can go backwards too? problem says wormholes are one-way forward, but normal travel presumably bidirectional... actually we only go 0->n-1 so only forward matters
    }
    
    // Wormhole edges
    for (int i = 0; i < w; i++) {
        int x, y; cin >> x >> y;
        adj[x].push_back({y, 1});
    }
    
    // Dijkstra from 0 to n-1
    vector<int> dist(n, INT_MAX);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
    dist[0] = 0;
    pq.push({0, 0});
    
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;
        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    
    cout << dist[n-1] << "\n";
}