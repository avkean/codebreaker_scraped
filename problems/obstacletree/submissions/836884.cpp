#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

vector<vector<ll>> g;
vector<ll> L, R, dp1, dp2;

void dfs(ll u, ll p) {
    dp1[u] = dp2[u] = 0;
    for (ll v : g[u]) if (v != p) {
        dfs(v, u);
        dp1[u] += max(dp1[v] + llabs(L[u] - L[v]), dp2[v] + llabs(L[u] - R[v]));
        dp2[u] += max(dp1[v] + llabs(R[u] - L[v]), dp2[v] + llabs(R[u] - R[v]));
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n; cin >> n;
    g.resize(n + 1);
    L.resize(n + 1);
    R.resize(n + 1);
    dp1.resize(n + 1);
    dp2.resize(n + 1);

    for (ll i = 1; i <= n; i++) cin >> L[i] >> R[i];
    for (ll i = 0; i < n - 1; i++) {
        ll u, v; cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(1, 0);
    cout << max(dp1[1], dp2[1]);
}
