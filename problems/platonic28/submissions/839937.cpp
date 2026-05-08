#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, m;
    cin >> n >> m;

    string s;
    cin >> s;

    vector<vector<long long>> adj(n);
    vector<long long> indeg(n, 0);

    for (long long i = 0; i < m; i++) {
        long long x, y;
        cin >> x >> y;
        x--; y--;
        adj[x].push_back(y);
        indeg[y]++;
    }

    queue<long long> q;
    for (long long i = 0; i < n; i++) {
        if (indeg[i] == 0)
            q.push(i);
    }

    vector<vector<long long>> dp(n, vector<long long>(26, 0));
    long long processed = 0;
    long long ans = 0;

    while (!q.empty()) {
        long long u = q.front();
        q.pop();
        processed++;

        // Increment current node's letter
        dp[u][s[u] - 'a']++;

        ans = max(ans, dp[u][s[u] - 'a']);

        for (auto v : adj[u]) {
            for (int c = 0; c < 26; c++) {
                dp[v][c] = max(dp[v][c], dp[u][c]);
            }

            indeg[v]--;
            if (indeg[v] == 0)
                q.push(v);
        }
    }

    if (processed < n) {
        cout << -1 << "\n";
    } else {
        cout << ans << "\n";
    }

    return 0;
}