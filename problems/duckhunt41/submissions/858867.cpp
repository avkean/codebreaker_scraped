#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> dist(n + 1, -1);
    queue<int> bfsQ;

    dist[1] = 0;
    bfsQ.push(1);

    while (!bfsQ.empty()) {
        int curr = bfsQ.front();
        bfsQ.pop();

        for (int neighbor : adj[curr]) {
            if (dist[neighbor] == -1) {
                dist[neighbor] = dist[curr] + 1;
                bfsQ.push(neighbor);
            }
        }
    }

    for (int i = 2; i <= n; i++) {
        cout << dist[i];
        if (i < n) cout << " ";
    }
}
