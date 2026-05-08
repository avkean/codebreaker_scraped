#include <iostream>
#include <vector>
#include <array>
#include <string>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <map>
#include <unordered_map>
#include <set>
#include <unordered_set>
#include <stack>
#include <queue>
#include <deque>
#include <bitset>
#include <tuple>
#include <utility>
#include <numeric>
#include <functional>
#include <limits>
#include <climits>
#include <cassert>
#include <cstring>
#include <random>
#include <chrono>
#include <fstream>
using namespace std;
 
typedef long long ll;
typedef unsigned long long ull;
typedef pair<ll, ll> pll;
typedef tuple<ll, ll, ll> tll;
typedef tuple<ll,ll,ll,ll> qll;
typedef tuple<ll,ll,ll,ll,ll> qtll;
typedef vector<int> vi;
typedef vector<vector<int> > vvi;
typedef vector<ll> vll;
typedef vector<vector<ll> > vvll;
typedef vector<vector<vector<ll> > > vvvll;
typedef vector<pair<ll,ll> > vpll;
typedef vector<vector<pair<ll,ll> > > vvpll;
typedef vector<tuple<ll,ll,ll> > vtll;
typedef vector<tuple<ll,ll,ll,ll> > vqll;
typedef vector<bool> vb;
typedef vector<vector<bool> > vvb;
typedef map<ll, ll> mpll;
typedef unordered_map<ll, ll> umpll;
typedef priority_queue<ll> pqmaxll;
typedef priority_queue<ll, vector<ll>, greater<ll> > pqminll;
typedef priority_queue<pll> pqmaxpll;
typedef priority_queue<pll, vector<pll>, greater<pll> > pqminpll;
#define fi first
#define se second
 
const long long INF = 1000000000000000067;
const long long M1 = 998244353;
const long long M2 = 1000000007;
const long long M3 = 1000000009;

//        _
//  _   _| |__
// | | | | '_ \
// | |_| | | | |
//  \__, |_| |_|
//  |___/         copyright

ll n, m, s, p;
vvll adj, adj_t, adj_scc;
vll order, a, scc, scc_sum, indeg;
vb vis, has_bar, scc_has_bar;
vll dp;

void dfs1(ll u) {
	vis[u] = true;
	for (const ll &v: adj[u]) {
		if (!vis[v]) dfs1(v);
	}
	order.push_back(u);
}

void dfs2(ll u, ll id) {
	vis[u] = true;
	
	for (const ll &v : adj_t[u]) {
		if (!vis[v]) dfs2(v, id);
	}
	
	scc[u] = id;
}

void dfs3(ll u) {
	vis[u] = true;
	
	for (const ll &v : adj[u]) {
		if (scc[v] != scc[u]) {
			adj_scc[scc[u]].emplace_back(scc[v]);
			indeg[scc[v]]++;
		}
		if (!vis[v]) dfs3(v);
	}
}

ll bst = 0;

void solve() {
	cin >> n >> m;
	
	adj.resize(n);
	adj_t.resize(n);
	adj_scc.resize(n);
	scc.resize(n);
	a.resize(n);
	scc_sum.resize(n, 0);
	has_bar.resize(n, false);
	scc_has_bar.resize(n, false);
	indeg.resize(n, 0);
	dp.resize(n, -INF);
	
	for (ll i = 0; i < m; i++) {
		ll u, v;
		cin >> u >> v;
		u--; v--;
		adj[u].emplace_back(v);
		adj_t[v].emplace_back(u);
	}
	
	for (ll u = 0; u < n; u++) cin >> a[u];
	
	/*
	for (ll u = 0; u < n; u++) cout << a[u] << " ";
	cout << "\n";
	*/
	
	cin >> s >> p; s--;
	
	for (ll i = 0; i < p; i++) {
		ll u; cin >> u; u--;
		has_bar[u] = true;
	}
	
	vis.assign(n, false);
	
	for (ll u = 0; u < n; u++) {
		if (!vis[u]) dfs1(u);
	}
	
	vis.assign(n, false);
	reverse(order.begin(), order.end());
	
	ll num_sccs = 0;
	for (ll i = 0; i < n; i++) {
		if (!vis[order[i]]) {
			dfs2(order[i], num_sccs);
			num_sccs++;
		}
	}
	
	for (ll u = 0; u < n; u++) {
		scc_sum[scc[u]] += a[u];
		scc_has_bar[scc[u]] = scc_has_bar[scc[u]] || has_bar[u];
	}
	
	vis.assign(n, false);
	dfs3(s);
	
	/*
	cout << "sccs: " << num_sccs << "\n";
	for (ll i = 0; i < n; i++) cout << scc[i] << " ";
	cout << "\n";
	for (ll i = 0; i < num_sccs; i++) cout << scc_sum[i] << " ";
	cout << "\n";
	*/
	
	//cout << "dfs4\n";
	//cout << scc[s] << "\n";
	
	ll bst = 0;
	queue<ll> q;
	q.emplace(scc[s]);
	dp[scc[s]] = scc_sum[scc[s]];
	if (scc_has_bar[scc[s]]) bst = max(bst, dp[scc[s]]);
	
	while (!q.empty()) {
		ll u = q.front();
		q.pop();
		
		for (const ll &v : adj_scc[u]) {
			indeg[v]--;
			if (indeg[v] == 0) q.emplace(v);
			dp[v] = max(dp[v], dp[u] + scc_sum[v]);
			if (scc_has_bar[v]) {
				bst = max(bst, dp[v]);
			}
		}
	}
	
	cout << bst << "\n";
}	

int main() {

	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);
	
	solve();
	
	return 0;
}
