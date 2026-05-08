#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn = 1e6 + 2;
ll MOD;
int low[maxn], dep[maxn];
bool vis[maxn];
int sccno[maxn];
vector<int> adj[maxn], g[maxn], s, topo;
int cur = 0, scc = 0;
int sz[maxn];
int dp[maxn];
ll cnt[maxn];

void dfs(int u) {
    low[u] = dep[u] = ++cur;
    vis[u] = 1;
    s.push_back(u);
    for (auto x : adj[u]) {
        if (!dep[x]) {
            dfs(x);
            low[u] = min(low[u], low[x]);
        } else if (vis[x]) {
            low[u] = min(low[u], dep[x]);
        }
    }
    if (low[u] == dep[u]) {
        while (true) {
            int node = s.back();
            s.pop_back();
            sccno[node] = scc;
            vis[node] = 0;
            if (u == node)
                break;
        }
        ++scc;
    }
}

int32_t main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int n, m;
    cin >> n >> m >> MOD;
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[--a].emplace_back(--b);
    }
    for (int i = 0; i < n; i++)
        if (!dep[i])
            dfs(i);
    for (int i = 0; i < n; i++) {
        sz[sccno[i]]++;
        for (int x : adj[i])
            if (sccno[x] != sccno[i])
                g[sccno[i]].emplace_back(sccno[x]);
    }
    for (int i = 0; i < scc; i++) {
        sort(g[i].begin(), g[i].end());
        g[i].erase(unique(g[i].begin(), g[i].end()), g[i].end());
    }
    vector<int> indeg(scc, 0);
    for (int u = 0; u < scc; u++) {
        for (int v : g[u])
            indeg[v]++;
    }
    queue<int> q;
    for (int i = 0; i < scc; i++) {
        dp[i] = sz[i];
        cnt[i] = 1;
        if (indeg[i] == 0)
            q.emplace(i);
    }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        topo.emplace_back(u);
        for (int v : g[u]) 
            if (--indeg[v] == 0)
                q.emplace(v);
    }
    pair<ll, ll> ans = {-1, -1};
    for (int i = topo.size() - 1; i >= 0; i--) {
        int u = topo[i];
        for (int v : g[u]) {
            if (dp[u] < dp[v] + sz[u]) {
                dp[u] = dp[v] + sz[u];
                cnt[u] = cnt[v];
            } else if (dp[u] == dp[v] + sz[u]) {
                cnt[u] += cnt[v];
                cnt[u] %= MOD;
            }
        }
    }
    for (int i = 0; i < scc; i++) {
        if (ans.first < dp[i]) {
            ans = {dp[i], cnt[i]};
        } else if (ans.first == dp[i]) {
            ans.second += cnt[i];
            ans.second %= MOD;
        }
    }
    cout << ans.first << '\n' << ans.second;
}