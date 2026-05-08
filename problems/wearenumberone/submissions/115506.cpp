#include <bits/stdc++.h>
using namespace std;

int T, N, M, R, S, A, start, ende, dist[50005], dist2[50005];
bitset<50005> vis, cyc, sel;
vector<int> adj[50005], dfst[50005];
vector<pair<int, int> > madj[50005];
pair<int, int> ed[50005];

void fdist(int n, int e, int d) {
	dist[n] = d;
	for (auto u : adj[n])
		if (u ^ e) fdist(u, n, d + 1);
}

void dfs(int n, int e, int d) {
	if (dist[n] <= d) return;
	A = max(A, dist[n]);
	for (auto u : adj[n])
		if (u ^ e) dfs(u, n, d + 1);
}

void gen(int n) {
	vis[n] = 1;
	for (auto u : madj[n])
		if (!vis[u.first]) {
			sel[u.second] = 1;
			dfst[n].push_back(u.first);
			dfst[u.first].push_back(n);
			gen(u.first);
		}
}

bool dfs2(int n, int e) {
	if (n == ende) {
		cyc[n] = 1;
		return 1;
	}
	for (auto u : dfst[n])
		if (u ^ e && dfs2(u, n)) {
			cyc[n] = 1;
			return 1;
		}
	return 0;
}

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> T;
	while (T--) {
		cin >> N >> M >> R >> S;
		A = start = ende = 0;
		vis.reset();
		sel.reset();
		cyc.reset();
		for (int i = 1; i <= N; i++) {
			adj[i].clear();
			dfst[i].clear();
			madj[i].clear();
			dist[i] = dist2[i] = 0;
		}
		for (int i = 1, u, v; i <= M; i++) {
			cin >> u >> v;
			if (u > v) swap(u, v);
			adj[u].push_back(v);
			adj[v].push_back(u);
			madj[u].emplace_back(v, i);
			madj[v].emplace_back(u, i);
			ed[i] = make_pair(u, v);
		}
		if (M == N - 1) {
			fdist(R, -1, 0);
			dfs(S, -1, 0);
			cout << A << '\n';
		} else {
			gen(1);
			for (int i = 1; i <= M; i++)
				if (!sel[i]) {
					start = ed[i].first;
					ende = ed[i].second;
					break;
				}
			dfs2(start, -1);
			if (cyc.count() == 3) {
				memset(dist, 127, sizeof dist);
				queue<pair<int, int> > Q;
				Q.emplace(0, R);
				dist[R] = 0;
				while (!Q.empty()) {
					auto ii = Q.front();
					Q.pop();
					if (dist[ii.second] ^ ii.first) continue;
					for (auto u : adj[ii.second])
						if (dist[u] > ii.first + 1) {
							dist[u] = ii.first + 1;
							Q.emplace(dist[u], u);
						}
				}
				memset(dist2, 127, sizeof dist2);
				Q.emplace(0, S);
				dist2[S] = 0;
				while (!Q.empty()) {
					auto ii = Q.front();
					Q.pop();
					if (dist2[ii.second] ^ ii.first || ii.first >= dist[ii.second]) continue;
					A = max(A, dist[ii.second]);
					for (auto u : adj[ii.second])
						if (dist2[u] > ii.first + 1) {
							dist2[u] = ii.first + 1;
							Q.emplace(dist2[u], u);
						}
				}
				cout << A << '\n';
				continue;
			}
			if (cyc[S]) {
				cout << "sportaflop\n";
				continue;
			}
			memset(dist, 127, sizeof dist);
			queue<pair<int, int> > Q;
			Q.emplace(0, R);
			dist[R] = 0;
			while (!Q.empty()) {
				auto ii = Q.front();
				Q.pop();
				if (dist[ii.second] ^ ii.first) continue;
				for (auto u : adj[ii.second])
					if (dist[u] > ii.first + 1) {
						dist[u] = ii.first + 1;
						Q.emplace(dist[u], u);
					}
			}
			memset(dist2, 127, sizeof dist2);
			Q.emplace(0, S);
			dist2[S] = 0;
			bool can = 0;
			while (!Q.empty()) {
				auto ii = Q.front();
				Q.pop();
				if (dist2[ii.second] ^ ii.first || ii.first >= dist[ii.second]) continue;
				if (cyc[ii.second]) {
					can = 1;
					break;
				}
				A = max(A, dist[ii.second]);
				for (auto u : adj[ii.second])
					if (dist2[u] > ii.first + 1) {
						dist2[u] = ii.first + 1;
						Q.emplace(dist2[u], u);
					}
			}
			if (can) cout << "sportaflop\n";
			else cout << A << '\n';
		}
	}
}
