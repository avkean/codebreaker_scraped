#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj, radj;
vector<int> order, comp;
vector<bool> visited;
int N, E;
long long X;

void dfs1(int u) {
    visited[u] = true;
    for (int v : adj[u]) if (!visited[v]) dfs1(v);
    order.push_back(u);
}

void dfs2(int u, int c) {
    comp[u] = c;
    for (int v : radj[u]) if (comp[v] == -1) dfs2(v, c);
}

int main() {
    cin >> N >> E >> X;
    adj.resize(N);
    radj.resize(N);
    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        u--; v--;
        adj[u].push_back(v);
        radj[v].push_back(u);
    }

    visited.assign(N, false);
    comp.assign(N, -1);
    order.clear();


    for (int i = 0; i < N; i++) if (!visited[i]) dfs1(i);
    reverse(order.begin(), order.end());

    int sccCount = 0;
    for (int u : order) if (comp[u] == -1) dfs2(u, sccCount++);

    vector<int> sz(sccCount, 0);
    for (int i = 0; i < N; i++) sz[comp[i]]++;

    vector<set<int>> dag(sccCount);
    for (int u = 0; u < N; u++) {
        for (int v : adj[u]) {
            int cu = comp[u], cv = comp[v];
            if (cu != cv) dag[cu].insert(cv);
        }
    }


    vector<long long> dp(sccCount, 0);
    vector<long long> count(sccCount, 0);

    vector<int> indeg(sccCount, 0);
    for (int u = 0; u < sccCount; u++)
        for (int v : dag[u]) indeg[v]++;

    queue<int> q;
    for (int i = 0; i < sccCount; i++) if (indeg[i] == 0) q.push(i);

    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (dp[u] == 0) { dp[u] = sz[u]; count[u] = 1; }
        for (int v : dag[u]) {
            if (dp[v] < dp[u] + sz[v]) {
                dp[v] = dp[u] + sz[v];
                count[v] = count[u] % X;
            } else if (dp[v] == dp[u] + sz[v]) {
                count[v] = (count[v] + count[u]) % X;
            }
            indeg[v]--;
            if (indeg[v] == 0) q.push(v);
        }
    }

    long long K = 0, total = 0;
    for (int i = 0; i < sccCount; i++) {
        if (dp[i] > K) {
            K = dp[i];
            total = count[i];
        } else if (dp[i] == K) {
            total = (total + count[i]) % X;
        }
    }

    cout << K << "\n" << total << "\n";
}