#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pi = pair<int,int>;

const int MAXN = 200005;

vector<int> adj[MAXN];
vector<int> dep(MAXN), low(MAXN), chi(MAXN), atp(MAXN);
vector<int> par(MAXN, -1);
vector<bool> vis(MAXN, false);

void tarjan(int u, int d) {
    vis[u] = true;
    dep[u] = low[u] = d;
    chi[u] = atp[u] = 0;

    for (int v : adj[u]) {
        if (!vis[v]) {
            par[v] = u;
            chi[u]++;
            tarjan(v, d + 1);

            low[u] = min(low[u], low[v]);

            // If removing u separates the graph at v
            if (u == 0) {
                // root special case handled after DFS
            } else if (low[v] >= dep[u]) {
                atp[u]++;
            }
        } else if (v != par[u]) {
            low[u] = min(low[u], dep[v]);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, e;
    cin >> n >> e;

    for (int i = 0; i < e; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    // Run DFS from root 0
    tarjan(0, 0);

    // Root special case: it’s an articulation point if it has more than 1 child
    if (chi[0] > 1) atp[0] = chi[0];

    // Maximum number of components formed
    int ans = 1; // at least 1
    for (int i = 0; i < n; i++) {
        if (i == 0) ans = max(ans, atp[i]);
        else ans = max(ans, atp[i] + 1);
    }

    cout << ans << "\n";
}
