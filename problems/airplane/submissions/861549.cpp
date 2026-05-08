#include<bits/stdc++.h>
using namespace std;

using ii = pair<int,int>;
int n,m;

constexpr int INF = 1e9+10;

// dist[u]=earliest time we can get to u if we just climb
vector<int> dijkstra(int src, const vector<int> &h, const vector<vector<int>> &adj) {
    priority_queue<ii,vector<ii>,greater<>> pq;
    vector<int> dist(n+1, INF);
    dist[src] = 0; pq.push({0, src});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (dist[u] < d) continue;
        for (auto v : adj[u]) {
            int t = max(dist[u]+1, h[v]);
            if(t >= dist[v]) continue;
            dist[v] = t; pq.push({dist[v], v});
        }
    }
    return dist;
}

signed main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);

    cin>>n>>m;
    vector<int> h(n+1);
    for(int i = 1;i<=n;i++) {
        cin>>h[i];
    }

    vector<vector<int>> adj(n+1);
    for (int i = 0; i < m; i++) {
        int u,v;cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    auto dl = dijkstra(1, h, adj);
    auto dr = dijkstra(n, h, adj);

    int ans = INF;

    for (int u = 1; u <= n; u++) {
        ans = min(ans, 2 * max(dl[u], dr[u]));
    }

    for (int u = 1; u <= n; u++) {
        for (int v : adj[u]) {
            ans = min(ans, 2 * max(dl[u], dr[v]) + 1);
        }
    }

    cout<<ans<<"\n";
}