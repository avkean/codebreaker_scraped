#include <bits/stdc++.h>
using namespace std;

#define int long long
#define INF 9e18

int n;
vector<vector<int>> adj, h, dp;

void dfs(int u, int p = -1) {
    for (int v : adj[u]) {
        if (v == p) continue;
        dfs(v, u);
        dp[u][0] += max(dp[v][0] + abs(h[v][0] - h[u][0]), dp[v][1] + abs(h[v][1] - h[u][0]));
        dp[u][1] += max(dp[v][0] + abs(h[v][0] - h[u][1]), dp[v][1] + abs(h[v][1] - h[u][1]));
    }
}

void solve() {
    cin >> n;
    adj.resize(n);
    h.resize(n, vector<int>(2));
    dp.resize(n, vector<int>(2));

    for (int i = 0; i < n; i++) cin >> h[i][0] >> h[i][1];
    for (int i = 1; i < n; i++) {
        int u, v; cin >> u >> v; u--, v--;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    dfs(0);
    cout << max(dp[0][0], dp[0][1]);
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    solve();
    return 0;
}
