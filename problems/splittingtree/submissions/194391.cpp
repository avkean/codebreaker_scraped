#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
#define int long long
#define mp make_pair
#define mt make_tuple
#define pb push_back
#define ppb pop_back
#define eb emplace_back
#define g0(a) get<0>(a)
#define g1(a) get<1>(a)
#define g2(a) get<2>(a)
#define g3(a) get<3>(a)
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
using db = double;
using ll = long long;
using ld = long double;
using ii = pair<int, int>;
using iii = tuple<int, int, int>;
using iiii = tuple<int, int, int, int>;
template<class key, class value = null_type, class cmp = less<key> >
using ordered_set = tree<key, value, cmp, rb_tree_tag, tree_order_statistics_node_update>;

int T, kk, n, ans, root, sz[300005], dep[300005], max_chd_sz[300005], d[2][300005], anc[25][300005];
vector<int> adj[300005], cent_sub[300005];

int init(int x, int e = -1) {
	anc[0][x] = e;
	for (int k = 1; k <= 20; k++)
		if (anc[k - 1][x] != -1)
			anc[k][x] = anc[k - 1][anc[k - 1][x]];
	for (auto u : adj[x]) if (u != e) {
		dep[u] = dep[x] + 1;
		int c_sz = init(u, x);
		sz[x] += c_sz;
		max_chd_sz[x] = max(max_chd_sz[x], c_sz);
	}
	return ++sz[x];
}

int cent(int x, int e = -1) {
	for (auto u : adj[x]) if (u != e) {
		if (sz[u] > n / 2) {
			return cent(u, x);
		}
	}
	return x;
}

int lca(int u, int v) {
	if (dep[u] < dep[v]) swap(u, v);
	for (int k = 20; k >= 0; k--)
		if (dep[u] - (1 << k) >= dep[v]) {
			u = anc[k][u];
		}
	if (u == v) return u;
	for (int k = 20; k >= 0; k--)
		if (anc[k][u] != -1 && anc[k][v] != -1 && anc[k][u] != anc[k][v]) {
			u = anc[k][u];
			v = anc[k][v];
		}
	return anc[0][u];
}

void dfs(int x, int e = -1) {
	// need to calculate centroid(s) for subtree of x, cent_sub[x]
	sz[x] = 1;
	max_chd_sz[x] = 0;
	for (auto u : adj[x]) if (u != e) {
		dfs(u, x);
		sz[x] += sz[u];
		max_chd_sz[x] = max(max_chd_sz[x], sz[u]);
		vector<int> cand_cent, new_cent_sub;
		vector<ii> cand_paths;
		if (cent_sub[x].empty()) {
			for (auto i : cent_sub[u]) {
				cand_paths.eb(i, anc[0][i]);
			}
		} else {
			for (auto i : cent_sub[u]) {
				for (auto j : cent_sub[x]) {
					cand_paths.eb(i, j);
				}
			}
		}
		for (auto [u, v] : cand_paths) {
			if (dep[u] < dep[v]) swap(u, v);
			int w = lca(u, v);
			
			cand_cent.pb(u);
			cand_cent.pb(v);
			
			// check u -- w
			for (int k = 20; k >= 0; k--) {
				if (anc[k][u] != -1 && dep[anc[k][u]] >= dep[w] && sz[x] - sz[anc[k][u]] > sz[x] / 2) {
					u = anc[k][u];
				}
			}
			// par[u] and par[par[u]] are possible centroids
			if (anc[0][u] != -1 && dep[anc[0][u]] >= dep[w]) cand_cent.pb(anc[0][u]);
			if (anc[1][u] != -1 && dep[anc[1][u]] >= dep[w]) cand_cent.pb(anc[1][u]);
			
			if (v != w) {
				// check v -- w
				for (int k = 20; k >= 0; k--) {
					if (anc[k][v] != -1 && dep[anc[k][v]] >= dep[w] && sz[x] - sz[anc[k][v]] > sz[x] / 2) {
						v = anc[k][v];
					}
				}
				// par[v] and par[par[v]] are possible centroids
				if (anc[0][v] != -1 && dep[anc[0][v]] >= dep[w]) cand_cent.pb(anc[0][v]);
				if (anc[1][v] != -1 && dep[anc[1][v]] >= dep[w]) cand_cent.pb(anc[1][v]);
			}
		}
		for (auto i : cand_cent) {
			if (i == -1) continue;
			if (max_chd_sz[i] <= sz[x] / 2 && sz[x] - sz[i] <= sz[x] / 2) {
				new_cent_sub.pb(i);
			}
		}
		sort(new_cent_sub.begin(), new_cent_sub.end());
		new_cent_sub.erase(unique(new_cent_sub.begin(), new_cent_sub.end()), new_cent_sub.end());
		assert(1 <= new_cent_sub.size() && new_cent_sub.size() <= 2);
		cent_sub[x] = new_cent_sub;
	}
	if (cent_sub[x].empty()) cent_sub[x].pb(x);
}

void dfs_2(int x, int e = -1) {
	// max_chd_sz[x] <= floor(t / 2)
	// t - sz[x] <= floor(t / 2)
	
	// case 1: t is even
	// max_chd_sz[x] <= t / 2
	// t / 2 <= sz[x]
	// max_chd_sz[x] <= t / 2 <= sz[x]
	// 2 * max_chd_sz[x] <= t <= 2 * sz[x]
	if (2 * max_chd_sz[x] <= n) d[0][2 * max_chd_sz[x]] += x;
	if (2 * sz[x] + 1 <= n) d[0][2 * sz[x] + 1] -= x;
	
	// case 2: t is odd
	// max_chd_sz[x] <= t / 2 - 1 / 2
	// t - sz[x] <= t / 2 - 1 / 2
	// 2 * max_chd_sz[x] <= t - 1
	// 2 * max_chd_sz[x] + 1 <= t
	// 2 * t - 2 * sz[x] <= t - 1
	// t <= 2 * sz[x] - 1
	// 2 * max_chd_sz[x] + 1 <= t <= 2 * sz[x] - 1
	if (2 * max_chd_sz[x] + 1 <= n) d[1][2 * max_chd_sz[x] + 1] += x;
	if (2 * sz[x] <= n) d[1][2 * sz[x]] -= x;
	for (auto u : adj[x]) if (u != e) {
		dfs_2(u, x);
	}
}

void dfs_3(int x, int e = -1) {
	// cut edge between x and par[x]
	ans += d[(n - sz[x]) & 1][n - sz[x]];
	for (auto u : adj[x]) if (u != e) {
		dfs_3(u, x);
	}
}

main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> T >> kk;
	while (T--) {
		cin >> n;
		for (int i = 1, u, v; i < n; i++) {
			cin >> u >> v;
			adj[u].pb(v);
			adj[v].pb(u);
		}
		if (n == 2) {
			if (kk == 1) cout << "2\n";
			else cout << "3\n";
			continue;
		}
		for (int i = 1; i <= n; i++) {
			sz[i] = dep[i] = max_chd_sz[i] = 0;
		}
		for (int k = 0; k <= 20; k++) {
			for (int i = 1; i <= n; i++) {				
				anc[k][i] = -1;
			}
		}
		if (kk == 1) {
			root = 1;
		} else {
			// find original centroid
			init(1);
			root = cent(1);
			for (int i = 1; i <= n; i++) {
				sz[i] = dep[i] = max_chd_sz[i] = 0;
			}
			for (int k = 0; k <= 20; k++) {
				for (int i = 1; i <= n; i++) {				
					anc[k][i] = -1;
				}
			}
		}
		init(root);
		dfs(root);
		// handle lower-tree case
		for (int i = 1; i <= n; i++) {
			if (i == root) continue;
			for (auto j : cent_sub[i]) ans += j;
		}
		if (kk == 1) {
			cout << ans << '\n';
			for (int i = 0; i <= n; i++) {
				adj[i].clear();
				cent_sub[i].clear();
				for (int j = 0; j < 2; j++) {
					d[j][i] = 0;
				}
			}
			ans = 0;
			continue;
		}
		// handle upper-tree case
		int fm = -1, sm = -1;
		for (auto i : adj[root]) {
			if (sz[i] > sz[sm]) sm = i;
			if (sz[sm] > sz[fm]) swap(fm, sm);
		}
		{
			// case A: edge to be cut is not in fm
			
			// sz[fm] <= floor(t / 2)
			// case 1: t is even
			// 2 * sz[fm] <= t
			if (2 * sz[fm] <= n) d[0][2 * sz[fm]] += root;
			// case 2: t is odd
			// sz[fm] <= t / 2 - 1 / 2
			// 2 * sz[fm] + 1 <= t
			if (2 * sz[fm] + 1 <= n) d[1][2 * sz[fm] + 1] += root;
			dfs_2(fm, root);
			for (int i = 1; i <= n; i++) {
				for (int j = 0; j < 2; j++) {
					d[j][i] += d[j][i - 1];
				}
			}
			for (auto i : adj[root]) if (i != fm) {
				dfs_3(i, root);
			}
		}
		{
			// case B: edge to be cut is in fm
			assert(sm != -1);
			for (int i = 0; i <= n; i++) {
				for (int j = 0; j < 2; j++) {
					d[j][i] = 0;
				}
			}
			// sz[sm] <= floor(t / 2)
			// case 1: t is even
			// 2 * sz[sm] <= t
			if (2 * sz[sm] <= n) d[0][2 * sz[sm]] += root;
			// case 2: t is odd
			// sz[sm] <= t / 2 - 1 / 2
			// 2 * sz[sm] + 1 <= t
			if (2 * sz[sm] + 1 <= n) d[1][2 * sz[sm] + 1] += root;
			dfs_2(sm, root);
			for (int i = 1; i <= n; i++) {
				for (int j = 0; j < 2; j++) {
					d[j][i] += d[j][i - 1];
				}
			}
			dfs_3(fm, root);
		}
		cout << ans << '\n';
		for (int i = 0; i <= n; i++) {
			adj[i].clear();
			cent_sub[i].clear();
			for (int j = 0; j < 2; j++) {
				d[j][i] = 0;
			}
		}
		ans = 0;
	}
}
