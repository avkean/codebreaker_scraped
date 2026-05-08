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
typedef pair<long long, long long> pll;
typedef tuple<long long, long long, long long> tll;
typedef tuple<long long, long long, long long, long long> qll;
typedef tuple<long long, long long, long long, long long, long long> qtll;
typedef vector<int> vi;
typedef vector<vector<int> > vvi;
typedef vector<long long> vll;
typedef vector<vector<long long> > vvll;
typedef vector<vector<vector<long long> > > vvvll;
typedef vector<pair<long long, long long> > vpll;
typedef vector<vector<pair<long long, long long> > > vvpll;
typedef vector<tuple<long long, long long, long long> > vtll;
typedef vector<tuple<long long, long long, long long, long long> > vqll;
typedef vector<bool> vb;
typedef vector<vector<bool> > vvb;
typedef map<ll, ll> mpll;
typedef priority_queue<ll> pqmaxll;
typedef priority_queue<ll, vector<ll>, greater<ll> > pqminll;
typedef priority_queue<pll> pqmaxpll;
typedef priority_queue<pll, vector<pll>, greater<pll> > pqminpll;
 
const long long INF = 1000000000000000067;
const long long M1 = 998244353;
const long long M2 = 1000000007;
const long long M3 = 1000000009;
const long long M4 =  676767676;
const long long MAX_BI = 1500;
 
/*
//        _
//  _   _| |__
// | | | | '_ \
// | |_| | | | |
//  \__, |_| |_|
//  |___/         copyright
*/

ll n, m, LOG_N, sum_edges = 0;
vvpll adj;
vvll par, mx;
vll depth, rep;
vtll edges;
vb used;

ll find_rep(ll x) {
	if (rep[x] == x) return x;
	return rep[x] = find_rep(rep[x]);
}

void unite(ll x, ll y) {
	ll rep_x = find_rep(x);
	ll rep_y = find_rep(y);

	if (rep_x == rep_y) return;

	if (rep_x < rep_y) rep[rep_y] = rep_x;
	else rep[rep_x] = rep_y;
}

void dfs(ll u, ll p) {
	par[u][0] = p;

	for (const auto &[v, w] : adj[u]) {
		if (v == p) continue;
		depth[v] = depth[u] + 1;
		mx[v][0] = w;
		dfs(v, u);
	}
}

ll kth_ancestor(ll &x, ll k) {
	ll s = -INF;

	for (ll i = 0; i <= LOG_N; i++) {
		if (k & (1 << i)) {
			s = max(s, mx[x][i]);
			x = par[x][i];
		}
	}

	return s;
}

ll lca(ll x, ll y) {
	ll s = -INF;

	if (depth[x] < depth[y]) swap(x, y);
	s = max(s, kth_ancestor(x, depth[x] - depth[y]));

	if (x == y) return s;

	for (ll j = LOG_N; j >= 0; j--) {
		if (par[x][j] != par[y][j]) {
			s = max({s, mx[x][j], mx[y][j]});
			x = par[x][j]; y = par[y][j]; 
		}
	}

	return max({s, mx[x][0], mx[y][0]});
}

void solve() {
	cin >> n >> m;

	LOG_N = log2(n) + 1;
	adj.resize(n);
	par.resize(n, vll(LOG_N+1, 0)); mx.resize(n, vll(LOG_N+1, -INF));
	depth.resize(n, 0); rep.resize(n);

	iota(rep.begin(), rep.end(), 0);

	edges.resize(m);
	used.resize(m, false);

	priority_queue<qll, vector<qll>, greater<qll> > pq;

	for (ll i = 0; i < m; i++) {
		cin >> get<0>(edges[i]) >> get<1>(edges[i]) >> get<2>(edges[i]);
		get<0>(edges[i])--; get<1>(edges[i])--;
		pq.emplace(get<2>(edges[i]), get<0>(edges[i]), get<1>(edges[i]), i);
 	}

 	while (!pq.empty()) {
 		auto [w, x, y, i] = pq.top();
 		pq.pop();

 		if (find_rep(x) == find_rep(y)) continue;

 		used[i] = true;
 		unite(x, y);
 		sum_edges += w;

 		adj[x].emplace_back(y, w);
 		adj[y].emplace_back(x, w);
 	}

 	dfs(0, 0);

 	for (ll i = 1; i <= LOG_N; i++) {
 		for (ll u = 0; u < n; u++) {
 			par[u][i] = par[par[u][i-1]][i-1];
 			mx[u][i] = max(mx[u][i-1], mx[par[u][i-1]][i-1]);
 		}
 	}

 	for (ll i = 0; i < m; i++) {
 		if (used[i]) {
 			cout << sum_edges << "\n";
 			continue;
 		}

 		auto [u, v, w] = edges[i];

 		ll s = lca(u, v);

 		//cout << s << " " << w << "\n";

 		cout << sum_edges - s + w << "\n";
 	}
}

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);

	solve();

	return 0;
}
