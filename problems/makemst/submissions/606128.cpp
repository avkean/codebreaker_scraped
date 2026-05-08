#include <bits/stdc++.h>
using namespace std;
#define int long long

int n, m = 1, a[500005], ans = 0;
vector<int> g[500005];
int up[500005][20];

void dfs(int v, int p) {
	up[v][0] = p;
	int i, mn = a[v] + a[p];
	for (i = 1; i < 20; i++) {
		up[v][i] = up[up[v][i - 1]][i - 1];
		if (up[v][i] == 0) break;
		mn = min(mn, (i + 1) * a[up[v][i]] + a[v]);
	}
	mn = min(mn, (i + 1) * a[m] + a[v]);
	if (v != m) ans += mn;
	for (const int u : g[v])
		if (u != p) dfs(u, v);
}

int32_t main() {
	ios::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		if (a[i] < a[m]) m = i;
	}
	for (int i = 1; i < n; i++) {
		int u, v; cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	
	dfs(m, 0);
	cout << ans;
}
