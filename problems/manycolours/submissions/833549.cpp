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
	ll u, v, c, w;
	
	Edge(ll _u, ll _v, ll _c, ll _w) : u(_u), v(_v), c(_c), w(_w) {}
	
	inline ll oth(ll x) const { return (u ^ v) ^ x; }
};

struct Query {
	ll x, y, qIdx;
	Query(ll _x, ll _y, ll _qIdx) : x(_x), y(_y), qIdx(_qIdx) {}
};

ll n, q, LOG_N;
vector<vector<Edge>> adj;
vvll par;
vector<vector<Query>> aQuery, bQuery;
vll depth, dist, ans;
vll currSum, currCnt;

void dfs1(ll u, ll p) {
	par[u][0] = p;
	for (const Edge &e : adj[u]) {
		ll v = e.oth(u);
		if (v == p) continue;
		depth[v] = depth[u] + 1;
		dist[v] = dist[u] + e.w;
		dfs1(v, u);
	}
}

ll kthAncestor(ll x, ll k) {
	for (ll j = 0; j <= LOG_N; j++) {
		if (k & (1LL<<j)) x = par[x][j];
	}
	return x;
}

ll lca(ll u, ll v) {
	if (depth[u] < depth[v]) swap(u, v);
	u = kthAncestor(u, depth[u] - depth[v]);
	
	//cout << "phase1\n";
	
	if (u == v) return u;
	
	//cout << "phase2\n";
	
	for (ll j = LOG_N; j >= 0; j--) {
		//cout << "j: " << j << "\n";
		//cout << "par[u][j]: " << par[u][j] << "\n";
		//cout << "par[v][j]: " << par[v][j] << "\n";
		if (par[u][j] != par[v][j]) {
			u = par[u][j];
			v = par[v][j];
		}
	}
	
	//cout << "finish\n";
	
	return par[u][0];
}

void dfs2(ll u, ll p) {
	
	for (const Query &qa : aQuery[u]) {
		ans[qa.qIdx] -= 2 * ((currCnt[qa.x] * qa.y) - currSum[qa.x]);
	}
	
	for (const Query &qb : bQuery[u]) {
		ans[qb.qIdx] += (currCnt[qb.x] * qb.y) - currSum[qb.x];
	}
	
	for (const Edge &e : adj[u]) {
		ll v = e.oth(u);
		if (v == p) continue;
		
		currSum[e.c] += e.w;
		currCnt[e.c]++;
		
		dfs2(v, u);
		
		currSum[e.c] -= e.w;
		currCnt[e.c]--;
	}
}

void solve() {
	cin >> n >> q;
	
	LOG_N = log2(n) + 1;
	
	adj.resize(n);
	par.resize(n, vll(LOG_N+1, 0));
	depth.resize(n, 0LL);
	dist.resize(n, 0LL);
	
	for (ll i = 0; i < n - 1; i++) {
		ll u, v, c, w;
		cin >> u >> v >> c >> w;
		u--; v--;
		adj[u].emplace_back(u, v, c, w);
		adj[v].emplace_back(u, v, c, w);
	}
	
	dfs1(0, 0);
	
	//cout << "hi\n";
	
	for (ll j = 1; j <= LOG_N; j++) {
		for (ll u = 0; u < n; u++) {
			par[u][j] = par[par[u][j-1]][j-1];
		}
	}
	
	//cout << "hi2\n";
	
	ans.resize(q);
	aQuery.resize(n);
	bQuery.resize(n);
	currSum.resize(n, 0LL);
	currCnt.resize(n, 0LL);
	
	for (ll i = 0; i < q; i++) {
		ll x, y, u, v;
		cin >> x >> y >> u >> v;
		u--; v--;
		
		ll l = lca(u, v);
		
		aQuery[l].emplace_back(x, y, i);
		bQuery[u].emplace_back(x, y, i);
		bQuery[v].emplace_back(x, y, i);
		
		ans[i] = dist[u] + dist[v] - 2 * dist[l];
	}
	
	//cout << "hi3\n";
	
	dfs2(0, 0);
	
	for (ll i = 0; i < q; i++) cout << ans[i] << "\n";
}

int main() {

	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);
	
	solve();
	
	return 0;
}	
