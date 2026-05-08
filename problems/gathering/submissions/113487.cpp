#include <bits/stdc++.h>
using namespace std;

int n, m, a, b, restrict[100005], edges[100005];
vector <int> adjlist[100005], tob[100005];
bool vis[100005], ans[100005];
queue <int> q;

void dfs(int x, int p) {
	ans[x] = 1;
	for (auto it:adjlist[x]) {
		if (it == p) continue;
		if (tob[it].size() != 0) continue;
		dfs(it, x);
	}
}

int main() {
	cin >> n >> m;
	for (int i = 0; i < n-1; i++) {
		cin >> a >> b;
		adjlist[a].push_back(b);
		adjlist[b].push_back(a);
		edges[a]++;
		edges[b]++;
	}
	for (int i = 0; i < m; i++) {
		cin >> a >> b;
		tob[a].push_back(b);
		restrict[b]++;
	}
	for (int i = 1; i <= n; i++) {
		if (adjlist[i].size() == 1) {;
			if (restrict[i] == 0) q.push(i);
		}
	}
	int x = 0;
	while (!q.empty()) {
		x = q.front(); q.pop();
		if (vis[x]) continue;
		vis[x] = 1;
		for (auto it:tob[x]) {
			if (vis[it]) continue;
			restrict[it]--;
			if (restrict[it] == 0 and edges[it] == 1) q.push(it);
		}
		for (auto it:adjlist[x]) {
			if (vis[it]) continue;
			edges[it]--;
			if (restrict[it] == 0 and edges[it] == 1) q.push(it);
		}
	}
	bool fail = false;
	for (int i = 1; i <= n; i++) {
		if (!vis[i]) fail = true;
	}
	if (fail) {for (int i = 1; i <= n; i++) cout << "0\n";}
	else {
		dfs(x, -1);
		for (int i = 1; i <= n; i++) cout << ans[i] << "\n";
	}
}