#include "sphinx.h"
#include <bits/stdc++.h>
using namespace std;
#define REP(i,a,b) for(int i=a;i<b;i++)
#pragma GCC optimize("O3")
int simulate_experiment(int N, vector<int> adj[], std::vector<int> C) {
	int components_cnt = 0;
	std::vector<bool> vis(N, false);
	for (int i = 0; i < N; i++) {
		if (vis[i])
			continue;
		components_cnt++;

		std::queue<int> q;
		vis[i] = true;
		q.push(i);
		while (!q.empty()) {
			int cur = q.front();
			q.pop();
			for (int nxt : adj[cur])
				if (!vis[nxt] && C[nxt] == C[cur]) {
					vis[nxt] = true;
					q.push(nxt);
				}
		}
	}
	return components_cnt;
}
struct ufds {
	vector<int> par;
	int n;
	ufds(int _n): n(_n), par(_n, -1) {}
	int onion(int x) {
		if(par[x] < 0)
			return x;
		return par[x] = onion(par[x]);
	}
	void unite(int x, int y) {
		x = onion(x);
		y = onion(y);
		if(x == y)
			return;
		if(par[x] < par[y])
			swap(x, y);
		par[y] += par[x];
		par[x] = y;
	}
};
std::vector<int> find_colours(int N, std::vector<int> X, std::vector<int> Y) {
	vector<int> adj[N];
	for(int i=0;i<(int)X.size();i++) {
		adj[X[i]].push_back(Y[i]);
		adj[Y[i]].push_back(X[i]);
	}
	ufds u(N);
	for(int i=0;i<N;i++) {
		vector<int> cc;
		for(auto j: adj[i])
			if(j < i)
				cc.push_back(j);
		sort(cc.begin(),cc.end(),[&u](int a, int b) {
			return u.onion(a) < u.onion(b);
		});
		cc.resize(unique(cc.begin(),cc.end(),[&u](int a, int b) {
			return u.onion(a) == u.onion(b);
		})-cc.begin());
		while(1) {
			vector<int> E(N, N), C(N, N);
			for(auto j: cc)
				E[j] = -1, C[j] = -j;
			E[i] = -1;
			C[i] = 1;
			if(perform_experiment(E) == simulate_experiment(N,adj,C))
				break;
			int l = -1, h = int(cc.size()) - 1;
			while(h - l > 1) {
				int mid = (l + h) / 2;
				fill(E.begin(),E.end(),N);
				fill(C.begin(),C.end(),N);
				for(int j=0;j<=mid;j++)
					E[cc[j]] = -1, C[cc[j]] = -j;
				E[i] = -1;
				C[i] = 1;
				if(perform_experiment(E) == simulate_experiment(N,adj,C))
					l = mid;
				else
					h = mid;
			}
			u.unite(cc[h], i);
			swap(cc[h],cc.back());
			cc.pop_back();
		}
	}
	vector<vector<int>> disc;
	int discRev[N];
	for(int i=0;i<N;i++)
		if(u.onion(i) == i) {
			discRev[i] = int(disc.size());
			disc.push_back({i});
		}
	for(int i=0;i<N;i++)
		if(u.onion(i) != i) {
			discRev[i] = discRev[u.onion(i)];
			disc[discRev[i]].push_back(i);
		}
	int cur = disc.size();
	if(cur == 1) {
		for(int i=0;i<N;i++) {
			vector<int> E(N,i);
			E[0] = -1;
			if(perform_experiment(E) != simulate_experiment(N,adj,E)) {
				fill(E.begin(),E.end(),i);
				return E;
			}
		}
	}
	vector<vector<int>> adjNew(cur);
	for(int i=0;i<int(X.size());i++)
		if(discRev[X[i]] != discRev[Y[i]]) {
			int x = discRev[X[i]];
			int y = discRev[Y[i]];
			adjNew[x].push_back(y);
			adjNew[y].push_back(x);
		}
	for(int i=0;i<cur;i++) {
		sort(adjNew[i].begin(),adjNew[i].end());
		adjNew[i].resize(unique(adjNew[i].begin(),adjNew[i].end())-adjNew[i].begin());
	}
	vector<int> col(cur,0);
	vector<bool> vis(cur, 0);
	auto dfs = [&adjNew,&col,&vis](auto &dfs, int x) -> void {
		vis[x] = 1;
		for(auto i: adjNew[x])
			if(!vis[i]) {
				col[i] = !col[x];
				dfs(dfs, i);
			}
	};
	dfs(dfs, 0);
	vector<int> cells[2];
	for(int i=0;i<cur;i++)
		cells[col[i]].push_back(i);
	vector<int> G(N);
	for(int i = 0; i < N; i++) {
		while(1) {
			vector<int> E(N, N), C(N, N);
			for(auto j: cells[0])
				for(auto k: disc[j])
					E[k] = C[k] = i;
			for(auto j: cells[1])
				for(auto k: disc[j])
					E[k] = -1, C[k] = ~j;
			if(perform_experiment(E) == simulate_experiment(N,adj,C))
				break;
			int l = -1, h = int(cells[1].size()) - 1;
			while(h - l > 1) {
				int mid = (l + h) / 2;
				fill(E.begin(),E.end(),N);
				fill(C.begin(),C.end(),N);
				for(auto j: cells[0])
					for(auto k: disc[j])
						E[k] = C[k] = i;
				for(int j = 0; j <= mid; j++)
					for(auto k: disc[cells[1][j]])
						E[k] = -1, C[k] = ~j;
				if(perform_experiment(E) == simulate_experiment(N,adj,C))
					l = mid;
				else
					h = mid;
			}
			for(auto j: disc[cells[1][h]])
				G[j] = i;
			swap(cells[1][h],cells[1].back());
			cells[1].pop_back();
		}
	}
	cells[0].clear();
	cells[1].clear();
	for(int i=0;i<cur;i++)
		cells[col[i]].push_back(i);
	for(int i = 0; i < N; i++) {
		while(1) {
			vector<int> E(N, N), C(N, N);
			for(auto j: cells[1])
				for(auto k: disc[j])
					E[k] = C[k] = i;
			for(auto j: cells[0])
				for(auto k: disc[j])
					E[k] = -1, C[k] = ~j;
			if(perform_experiment(E) == simulate_experiment(N,adj,C))
				break;
			int l = -1, h = int(cells[0].size()) - 1;
			while(h - l > 1) {
				int mid = (l + h) / 2;
				fill(E.begin(),E.end(),N);
				fill(C.begin(),C.end(),N);
				for(auto j: cells[1])
					for(auto k: disc[j])
						E[k] = C[k] = i;
				for(int j = 0; j <= mid; j++)
					for(auto k: disc[cells[0][j]])
						E[k] = -1, C[k] = ~j;
				if(perform_experiment(E) == simulate_experiment(N,adj,C))
					l = mid;
				else
					h = mid;
			}
			for(auto j: disc[cells[0][h]])
				G[j] = i;
			swap(cells[0][h],cells[0].back());
			cells[0].pop_back();
		}
	}
	return G;
}