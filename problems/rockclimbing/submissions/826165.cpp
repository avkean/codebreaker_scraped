#include <bits/stdc++.h>
#define int long long
using namespace std;

struct Rock {
    int x, y, s;
};

int n;
vector<vector<int>> dag;     
vector<vector<int>> reach;  

struct HopcroftKarp {
    int n, m;
    vector<vector<int>> adj;
    vector<int> dist, pairU, pairV;

    HopcroftKarp(int n, int m) : n(n), m(m) {
        adj.assign(n, {});
        pairU.assign(n, -1);
        pairV.assign(m, -1);
        dist.resize(n);
    }

    void addEdge(int u, int v) {
        adj[u].push_back(v);
    }

    bool bfs() {
        queue<int> q;
        for (int u = 0; u < n; u++) {
            if (pairU[u] == -1) {
                dist[u] = 0;
                q.push(u);
            } else {
                dist[u] = LLONG_MAX;
            }
        }

        bool found = false;

        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                int u2 = pairV[v];
                if (u2 == -1) {
                    found = true;
                } else if (dist[u2] == LLONG_MAX) {
                    dist[u2] = dist[u] + 1;
                    q.push(u2);
                }
            }
        }
        return found;
    }

    bool dfs(int u) {
        for (int v : adj[u]) {
            int u2 = pairV[v];
            if (u2 == -1 || (dist[u2] == dist[u] + 1 && dfs(u2))) {
                pairU[u] = v;
                pairV[v] = u;
                return true;
            }
        }
        dist[u] = LLONG_MAX;
        return false;
    }

    int maxMatching() {
        int matching = 0;
        while (bfs()) {
            for (int u = 0; u < n; u++) {
                if (pairU[u] == -1 && dfs(u))
                    matching++;
            }
        }
        return matching;
    }
};

void dfs(int src, int u, vector<bool>& vis) {
    for (int v : dag[u]) {
        if (!vis[v]) {
            vis[v] = true;
            reach[src].push_back(v);
            dfs(src, v, vis);
        }
    }
}

signed main() {

    cin >> n;
    vector<Rock> rocks(n);

    for (int i = 0; i < n; i++) {
        cin >> rocks[i].x >> rocks[i].y >> rocks[i].s;
    }

    dag.assign(n, {});
    reach.assign(n, {});

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) continue;
            if (rocks[i].y < rocks[j].y) {
                int dx = abs(rocks[i].x - rocks[j].x);
                int dy = abs(rocks[i].y - rocks[j].y);
                if (max(dx, dy) <= max(rocks[i].s, rocks[j].s)) {
                    dag[i].push_back(j);
                }
            }
        }
    }

    for (int i = 0; i < n; i++) {
        vector<bool> vis(n, false);
        dfs(i, i, vis);
    }

    HopcroftKarp hk(n, n);
    for (int i = 0; i < n; i++) {
        for (int j : reach[i]) {
            hk.addEdge(i, j);
        }
    }

    int matching = hk.maxMatching();
    if (matching == 0) {
        cout << -1;
        return 0;
    }

    int minPathCover = n - matching;
    int answer = minPathCover + 1;
    cout << answer;

    return 0;
}

