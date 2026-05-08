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

struct Edge {
	ll u, v, c;
	
	Edge() : u(-1), v(-1), c(-1) {}
	Edge(ll _u, ll _v, ll _c) : u(_u), v(_v), c(_c) {}
	
	inline ll oth(ll x) { return (u ^ v) ^ x; }
};

ll n;
vvll adj;
vector<Edge> edges;
vll par, sz;
ll ans = 0;

ll find_par(ll x) {
	if (x == par[x]) return x;
	return par[x] = find_par(par[x]);
}

void unite(ll u, ll v) {
	if (u == -1 || v == -1) return;
	
	ll par_u = find_par(u);
	ll par_v = find_par(v);
	
	if (par_u == par_v) return;
	
	if (sz[par_u] < sz[par_v]) swap(u, v);
	par[par_v] = par_u;
	sz[par_u] += sz[par_v];
}

void dfs(ll u, ll p, ll prev_c, ll prev_edgeIdx) {
	ll blackrep = -1, redrep = -1;
	for (const ll &edgeIdx : adj[u]) {
		ll v = edges[edgeIdx].oth(u);
		if (v == p) continue;
		
		//cout << "u: " << u << ", v: " << v << ", c: " << edges[edgeIdx].c << "\n";
		ll c = edges[edgeIdx].c;
		
		if (c == prev_c) {
			//cout << "unite: " << edgeIdx << " " << prev_edgeIdx << "\n";
			unite(edgeIdx, prev_edgeIdx);
		}
		
		if (c == 0) {
			unite(edgeIdx, redrep);
			redrep = edgeIdx;
		}
		else {
			unite(edgeIdx, blackrep);
			blackrep = edgeIdx;
		}
		
		dfs(v, u, c, edgeIdx);
	}
}

ll choose2(ll idx) {
	if (idx == -1) return 0;
	ll par_idx = find_par(idx);
	return (sz[par_idx] * (sz[par_idx]+1));
}

ll crossOver(ll idx1, ll idx2) {
	if (idx1 == -1 || idx2 == -1) return 0;
	
	ll par_1 = find_par(idx1);
	ll par_2 = find_par(idx2);
	
	return sz[par_1] * sz[par_2];
}

void dfs2(ll u, ll p, ll prev_c, ll prev_edgeIdx) {
	
	bool r = true, b = true;
	for (const ll &edgeIdx : adj[u]) {
		ll v = edges[edgeIdx].oth(u);
		if (v == p) continue;
		ll c = edges[edgeIdx].c;
		
		
		if (c != prev_c) {
			if (c == 0) {
				if (r) {
					r = false;
					ans += choose2(edgeIdx);
					//cout << choose2(edgeIdx) << " " << edgeIdx << "\n";
					ans += crossOver(edgeIdx, prev_edgeIdx);
				}
			}
			else {
				if (b) {
					b = false;
					ans += choose2(edgeIdx);
					//cout << choose2(edgeIdx) << " " << edgeIdx << "\n";
					ans += crossOver(edgeIdx, prev_edgeIdx);
				}
			}
		}
		
		dfs2(v, u, c, edgeIdx);
	}
}
	
void solve() {
	cin >> n;
	
	adj.resize(n);
	par.resize(n);
	iota(par.begin(), par.end(), 0);
	sz.resize(n, 1);
	edges.resize(n - 1);
	
	for (ll i = 0; i < n - 1; i++) {
		ll u, v, c;
		cin >> u >> v >> c;
		u--; v--;
		edges[i] = Edge(u, v, c);
		adj[u].emplace_back(i);
		adj[v].emplace_back(i);
	}
	
	ll st = 0;
	for (ll i = 0; i < n; i++) {
		if (adj[i].size() == 1) {
			st = i;
			break;
		}
	}
	
	dfs(st, -1, -1, -1);
	dfs2(st, -1, -1, -1);
	
	cout << ans << "\n";
}	

int main() {

	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);
	
	solve();
	
	return 0;
}
