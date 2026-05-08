#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    vector<int> e(n);
    for (int &x : e) {
        cin >> x; x--;
    }

    vector<vector<int>> g(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v; cin >> u >> v; u--; v--;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    vector<int> p(n, -1), ord;
    ord.reserve(n);
    ord.push_back(0);
    for (int i = 0; i < ord.size(); i++) {
        int u = ord[i];
        for (int v : g[u]) {
            if (v == p[u]) continue;
            p[v] = u;
            ord.push_back(v);
        }
    }

    int z = 0;
    for (int u = 1; u < n; u++) {
        if (g[u].size() == 1) z++;
    }

    vector<int> need(n, 0), v(n, 0);
    for (int i = 0; i < z; i++) need[e[i]]++;

    int ans = 0;
    for (int i = n - 1; i >= 0; i--) {
        int u = ord[i];
        if (u != 0 && g[u].size() == 1) v[u] = 1;
        int take = min(v[u], need[u]);
        ans += take;
        if (p[u] != -1) v[p[u]] += v[u] - take;
    }

    cout << ans;
}
