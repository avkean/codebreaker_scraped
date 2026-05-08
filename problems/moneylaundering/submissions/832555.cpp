#include<bits/stdc++.h>
using namespace std;

using f64 = long double;
#define int long long

int n,m,base,target;

constexpr f64 INF = 1e18;

struct PartialEdge {
    int v; 
    int w1, w2;
};

vector<int> dijkstra(vector<vector<PartialEdge>> &adj, int src, int target, int base, int maxEdges) {
    vector<vector<int>> dist(n+1, vector<int>(maxEdges+1, 0));
    priority_queue<tuple<int, int, int>> pq; // largest value first. {value, u, numedges}
    dist[src][0] = base;
    pq.push({base, src, 0});
    
    while (!pq.empty()) {
        auto [val, u, numEdges] = pq.top(); pq.pop();
        if (val < dist[u][numEdges]) continue;
        if (numEdges >= maxEdges) continue;

        for (auto [v, w1, w2] : adj[u]) {
            int newNumEdges = numEdges + 1;
            int newValue = (val * w1) / w2;
            if (dist[v][newNumEdges] < newValue) {
                dist[v][newNumEdges] = newValue;
                pq.push({newValue, v, newNumEdges});
            }
        }
    }

    return dist[target];
}

signed main() {
    cin>>n>>m>>base>>target;

    vector<vector<PartialEdge>> adj(n+1);
    for (int i = 0; i < m; i++) {
        int u, v, w1, w2; cin>> u >> v >> w1 >> w2;
        adj[u].push_back({v, w1, w2});
    }

    constexpr int maxEdges = 10;

    auto dist = dijkstra(adj, 1, target, base, maxEdges);

    int bestVal = 0;
    for (int numEdges = 0; numEdges <= maxEdges; numEdges++) {
        int val = dist[numEdges] * (maxEdges - numEdges) / (maxEdges);
        bestVal = max(bestVal, val);
    }

    cout<<bestVal<<endl;
}