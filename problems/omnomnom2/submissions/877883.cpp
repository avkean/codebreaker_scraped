#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> adj[500005];
long long subtree[500005];
long long ans = 0;

void dfs(int u, int parent) {
    subtree[u] = 1;
    for (int v : adj[u]) {
        if (v == parent) continue;
        dfs(v, u);
        subtree[u] += subtree[v];
    }
    if (parent != -1)
        ans += subtree[u] * (n - subtree[u]);
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cin >> n;
    for (int i = 0; i < n-1; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    dfs(1, -1);
    cout << ans * 2 << "\n";
}