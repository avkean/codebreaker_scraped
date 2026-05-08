#include <bits/stdc++.h>
using namespace std; //gave up and tried ai code... 

const int MAXN = 500005;
vector<int> adj[MAXN];
int n;
int dist[MAXN];
int parent[MAXN];

pair<int, int> bfs(int src) {
    fill(dist, dist + n + 1, -1);
    fill(parent, parent + n + 1, -1);
    queue<int> q;
    q.push(src);
    dist[src] = 0;
    int farthest = src, maxDist = 0;
    
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                parent[v] = u;
                q.push(v);
                if (dist[v] > maxDist) {
                    maxDist = dist[v];
                    farthest = v;
                }
            }
        }
    }
    return {farthest, maxDist};
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    cin >> n;
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    
    // Find diameter endpoints u and v
    auto [u, d1] = bfs(1);
    auto [v, D] = bfs(u);
    
    // Get diameter path and distances from both endpoints
    bfs(u);
    vector<int> path;
    for (int cur = v; cur != -1; cur = parent[cur]) path.push_back(cur);
    
    vector<int> distU(n + 1, -1), distV(n + 1, -1);
    queue<int> q;
    q.push(u); distU[u] = 0;
    while (!q.empty()) {
        int x = q.front(); q.pop();
        for (int y : adj[x]) if (distU[y] == -1) { distU[y] = distU[x] + 1; q.push(y); }
    }
    q.push(v); distV[v] = 0;
    while (!q.empty()) {
        int x = q.front(); q.pop();
        for (int y : adj[x]) if (distV[y] == -1) { distV[y] = distV[x] + 1; q.push(y); }
    }
    
    // Count diameter endpoints in subtrees around center(s)
    auto countInSubtree = [&](int root, int blocked) {
        queue<int> bfsQ;
        vector<bool> vis(n + 1, false);
        vis[blocked] = vis[root] = true;
        bfsQ.push(root);
        int cnt = 0;
        while (!bfsQ.empty()) {
            int x = bfsQ.front(); bfsQ.pop();
            if (distU[x] == D || distV[x] == D) cnt++;
            for (int y : adj[x]) if (!vis[y]) { vis[y] = true; bfsQ.push(y); }
        }
        return cnt;
    };
    
    if (D % 2 == 0) {
        // Single center node
        int center = path[D / 2];
        vector<int> counts;
        for (int nb : adj[center]) {
            int c = countInSubtree(nb, center);
            if (c > 0) counts.push_back(c);
        }
        int total = 0, maxCnt = 0;
        for (int c : counts) { total += c; maxCnt = max(maxCnt, c); }
        cout << total - maxCnt << "\n";
    } else {
        // Two center nodes connected by edge
        int c1 = path[D / 2], c2 = path[D / 2 + 1];
        cout << min(countInSubtree(c1, c2), countInSubtree(c2, c1)) << "\n";
    }
    
    return 0;
}
