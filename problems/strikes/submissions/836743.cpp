#include <bits/stdc++.h>
using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int n; cin >> n;
	vector<vector<int>> adj(n);
	for (int i = 1; i < n; i++) {
		int u, v; cin >> u >> v; u--; v--;
		adj[u].push_back(v);
		adj[v].push_back(u);
	}

	vector<int> p(n, -1), v(n, 0);
	queue<int> q0;
	q0.push(0);
	while (!q0.empty()) {
		int x = q0.front();
		q0.pop();
		for (int y : adj[x]) {
			if (y == p[x]) continue;
			p[y] = x;
			v[x]++;
			q0.push(y);
		}
	}

	vector<char> e(n, 0);
	vector<int> e1(n, 0);

	int q, ans = 1; cin >> q;
	while (q --> 0) {
		int x; cin >> x; x = abs(x); x--; 

		int z = v[x] - e1[x];
		if (p[x] != -1 && !e[p[x]]) z++;

		if (e[x]) {
			ans = ans - z + 1;
			e[x] = 0;
			if (p[x] != -1) e1[p[x]]--;
		} else {
			ans = ans + z - 1;
			e[x] = 1;
			if (p[x] != -1) e1[p[x]]++;
		}
		cout << ans << '\n';
	}
}
