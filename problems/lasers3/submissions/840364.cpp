#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ld = long double;
using ull = unsigned long long;
 
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
 
// https://codeforces.com/blog/entry/79148
class Timer: chrono::high_resolution_clock {
    const time_point start_time;
public:
    Timer(): start_time(now()) {}
    rep elapsed_time() const {
		return chrono::duration_cast<chrono::milliseconds>(now() - start_time).count();
	}
} timer;

struct Vertex {
	int ma, loc;
	Vertex() {
		ma = 0;
		loc = -1;
	}
	Vertex(int x, int y) {
		ma = x;
		loc = y;
	}
	Vertex(Vertex l, Vertex r) {
		if (l.ma > r.ma) {
			ma = l.ma;
			loc = l.loc;
		}
		else {
			ma = r.ma;
			loc = r.loc;
		}
	}
};

struct SegmentTree {
	int n;
	vector<Vertex> tree;
	SegmentTree(int n_) {
		n = n_;
		tree.resize(4 * n, Vertex());
	}
	void update(int p, int rl, int rr, int pos, int val) {
		if (rl == rr) {
			tree[p] = Vertex(val, val ? pos : -1);
		}
		else {
			int rm = (rl + rr) / 2;
			if (pos <= rm) {
				update(p * 2, rl, rm, pos, val);
			}
			else {
				update(p * 2 + 1, rm + 1, rr, pos, val);
			}
			tree[p] = Vertex(tree[p * 2], tree[p * 2 + 1]);
		}
	}
	Vertex query(int p, int rl, int rr, int l, int r) {
		if (rl == l && rr == r) {
			return tree[p];
		}
		int rm = (rl + rr) / 2;
		if (r <= rm) {
			return query(p * 2, rl, rm, l, r);
		}
		if (l > rm) {
			return query(p * 2 + 1, rm + 1, rr, l, r);
		}
		return Vertex(query(p * 2, rl, rm, l, rm), query(p * 2 + 1, rm + 1, rr, rm + 1, r));
	}
};

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	int n;
	cin >> n;
	vector<int> p(n), in(n, 0), l(n), r(n), rev(n);
	vector<ll> val(n), cost(n), res(n, 0), sz(n, 0), dp(n, 0);
	vector<bool> flip(n, 0);
	for (int i = 0; i < n; i++) {
		cin >> p[i];
	}
	for (int i = 0; i < n; i++) {
		cin >> val[i];
	}
	for (int i = 0; i < n; i++) {
		cin >> cost[i];
	}
	vector<vector<int>> graph(n);
	stack<pair<int, int>> stk;
	for (int i = 0; i < n; i++) {
		while (stk.size() && stk.top().first < p[i]) {
			stk.pop();
		}
		if (stk.size()) {
			graph[stk.top().second].push_back(i);
			in[i]++;
		}
		stk.push({p[i], i});
	}
	int cur = -1;
	auto dfs = [&] (auto self, int u)->void {
		l[u] = cur;
		rev[cur] = u;
		for (auto &v : graph[u]) {
			cur++;
			self(self, v);
		}
		r[u] = cur;
	};
	for (int i = 0; i < n; i++) {
		if (!in[i]) {
			cur++;
			dfs(dfs, i);
		}
	}
	SegmentTree xds(n);
	auto dfs2 = [&] (auto self, int u)->void {
		for (auto &v : graph[u]) {
			self(self, v);
			sz[u]++;
			res[u] += val[v] + res[v] - cost[u];
		}
		while (true) {
			Vertex v = xds.query(1, 0, n - 1, l[u], r[u]);
			if (v.loc == -1 || v.ma < cost[u]) {
				break;
			}
			xds.update(1, 0, n - 1, v.loc, 0);
			sz[u] += sz[rev[v.loc]];
			res[u] -= (cost[u] - cost[rev[v.loc]]) * sz[rev[v.loc]];
		}
		xds.update(1, 0, n - 1, l[u], cost[u]);
	};
	for (int i = 0; i < n; i++) {
		if (!in[i]) {
			dfs2(dfs2, i);
		}
	}
	auto dfs3 = [&] (auto self, int u)->void {
		for (auto &v : graph[u]) {
			self(self, v);
			dp[u] += dp[v];
		}
		dp[u] = max({dp[u], 0ll, res[u]});
	};
	ll ans = 0;
	for (int i = 0; i < n; i++) {
		if (!in[i]) {
			dfs3(dfs3, i);
			ans += dp[i];
		}
	}
	cout << ans;
	
	return 0;
}
