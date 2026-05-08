#include <bits/stdc++.h>
using namespace std;
#define int long long 

int n;
vector<bool> visited;
vector<int> parent, dist;
int mx = 0, id = -1, ct = 0;
vector<vector<int>> adj;

void dfs(int x, int p) {
	parent[x] = p;
	visited[x] = true;
	for (auto next : adj[x]) {
		if (!visited[next]) {
			dist[next] = dist[x] + 1;
			if (dist[next] > mx) {
				mx = dist[next];
				ct = 1; 
				id = next;
			} else if (dist[next] == mx) ct++;
			dfs(next, x);
		}
	}
}

int bfs(int x, int y, int k) {
	queue<int> q;
	vector<int> dist(n, -1);
	dist[x] = 0;
	q.push(x);
	while (!q.empty()) {
		int cur = q.front(); q.pop();
		for (int ne : adj[cur]) {
			if (dist[ne] != -1) continue;
			if (cur == x and ne == y) continue;
			q.push(ne);
			dist[ne] = dist[cur] + 1;
		}
	}
	int ans = 0;
	for (int i = 0; i < n; i++) 
		if (dist[i] == k and (adj[i].size() == 1 or n==1)) ans++;
	return ans;
}

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	
	cin >> n;
	adj.resize(n), visited.resize(n), parent.resize(n), dist.resize(n);
	
	for (int i = 0; i < n-1; i++) {
		int a, b; cin >> a >> b;
		adj[a-1].push_back(b-1);
		adj[b-1].push_back(a-1);
	}
	
	dfs(0, -1);
	int v0 = id;
	fill(visited.begin(), visited.end(), false);
	fill(parent.begin(), parent.end(), -1);
	mx = 0; id = -1; ct = 0;
	dfs(v0, -1);
	int v1 = id;
	
	vector<int> path;
	for (int cur = v1; cur != v0; cur = parent[cur]) 
		path.push_back(cur);
	path.push_back(v0);
	
	int l = path.size() - 1;
	int ans = -1;
	
	if (l % 2 == 0) {
		int c = path[l/2];
		int k = l/2;
		vector<int> d2(n, -1), first (n, -1);
		queue<int> q;
		d2[c] = 0; q.push(c);
		while(!q.empty()) {
			int x = q.front(); q.pop();
			for (int y : adj[x]) {
				if (d2[y] != -1) continue;
				d2[y] = d2[x] + 1;
				first[y] = (x == c ? y : first[x]);
				q.push(y);
			}
		}
		int tot = 0;
		unordered_map<int, int> mp;
		for (int i = 0; i < n; i++) {
			if (d2[i] == k and ((n==1) or (int)adj[i].size() == 1)) {
				tot++;
				mp[first[i]]++;
			}
		}
		int best = 0;
		for (auto it : mp) best = max(best, it.second);
		ans = tot - best;
	} else {
		int u = path[l/2];
		int v = path[l/2+1];
		ans = min(bfs(u, v, l/2), bfs(v, u, l/2));
	}
		
	cout << ans << '\n';
}
