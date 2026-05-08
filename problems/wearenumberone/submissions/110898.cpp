#include <bits/stdc++.h>
using namespace std;
#define FOR(i, a, b) for(int i = (int)a; i <= (int)b; i++)
#define DEC(i, a, b) for(int i = (int)a; i >= (int)b; i--)
typedef pair<int, int> pi;
#define f first
#define s second
#define pb push_back

int tc, n, m, r, sp, dist[50050][2], cychead;
vector<int> adj[50050];
set <int> cycle;
bool vis[50050];

void dfs(int x, int par) {
	if (vis[x]) {
		cychead = x;
		return;
	}
	vis[x] = true;
	for (auto it:adj[x]) {
		if (it == par) continue;
		dfs(it, x);
	}
}

bool findcyc(int x, int par) {
	if (vis[x]) {cycle.insert(x); return true;}
	vis[x] = true;
	bool gotcyc = false;
	for(auto it:adj[x]) {
		if (it == par) continue;
		if (findcyc(it, x)) gotcyc = true;
	}
	if (gotcyc) cycle.insert(x);
	return gotcyc;
}

void bfs(int x, int num) {
	FOR(i, 1, n) dist[i][num] = -1;
	dist[x][num] = 0;
	queue<int> q; while (!q.empty()) q.pop(); q.push(x);
	while (!q.empty()) {
		int cur = q.front(); q.pop();
		for(auto it:adj[cur]) {
			if (dist[it][num] != -1) continue;
			dist[it][num] = dist[cur][num] + 1;
			q.push(it);
		}
	}
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
	cin >> tc;
	while (tc--) {
		cin >> n >> m >> r >> sp;
		memset(dist, 0, sizeof dist);
		FOR(i, 1, n) adj[i].clear();
		FOR(i, 1, m) {
			int a, b; cin >> a >> b;
			adj[a].pb(b);
			adj[b].pb(a);
		}
		bfs(r, 0); bfs(sp, 1);
		
		//~ FOR(i, 1, n) printf("%d %d %d\n", i, dist[i][0], dist[i][1]);
		//~ cout << cycle.size() << " " << cychead << "\n";
		//~ for(auto it:cycle) cout << it << " ";
		//~ cout << "\n\n";
		
		int ans = 0;
		FOR(i, 1, n) if (dist[i][0] > dist[i][1]) ans = max(ans, dist[i][0]);
		if (m == n-1) {
			cout << ans << "\n";
			continue;
		}
		cycle.clear();
		memset(vis, 0, sizeof vis); dfs(r, -1);
		memset(vis, 0, sizeof vis); findcyc(cychead, -1);
		memset(vis, 0, sizeof vis); dfs(sp, -1);
		int d = 1e9, cl;
		for(auto it:cycle) {
			if (dist[it][1] < d) {
				cl = it;
				d = dist[it][1];
			}
		}
		if (dist[cl][1] < dist[cl][0] and cycle.size() >= 4) cout << "sportaflop\n";
		else cout << ans << "\n";
	}
}