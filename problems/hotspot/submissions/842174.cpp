#include <bits/stdc++.h>
using namespace std;

const int MAXN = 5005;

int n, m;
vector<int> adj[MAXN];

double score[MAXN];

int distA[MAXN], distB[MAXN];
long long waysA[MAXN], waysB[MAXN];

void bfs(int start, int dist[], long long ways[]) {
    for (int i = 0; i < n; i++) {
        dist[i] = -1;
        ways[i] = 0;
    }

    queue<int> q;
    dist[start] = 0;
    ways[start] = 1;
    q.push(start);

    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                ways[v] = ways[u];
                q.push(v);
            }
            else if (dist[v] == dist[u] + 1) {
                ways[v] += ways[u];
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int k;
    cin >> k;

    for (int i = 0; i < n; i++)
        score[i] = 0.0;

    while (k--) {
        int A, B;
        cin >> A >> B;

        bfs(A, distA, waysA);
        bfs(B, distB, waysB);

        int D = distA[B];
        long long total = waysA[B];

        for (int w = 0; w < n; w++) {
            if (distA[w] + distB[w] == D) {
                double contrib =
                    (double)waysA[w] * (double)waysB[w]
                    / (double)total;
                score[w] += contrib;
            }
        }
    }

    int best = 0;
    for (int i = 1; i < n; i++) {
        if (score[i] > score[best])
            best = i;
    }

    cout << best << "\n";
    return 0;
}