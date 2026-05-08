#include "more_lca.h"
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

ll N, LOG_N, t = 0;
vvll adj, par;
vll st, depth;

void dfs(ll u, ll p) {
	st[u] = t++;
	
	for (const ll &v : adj[u]) {
		if (v == p) continue;
		depth[v] = depth[u] + 1;
		par[v][0] = u;
		dfs(v, u);
	}
}

ll kthAncestor(ll u, ll k) {
	for (ll j = 0; j <= LOG_N; j++) {
		if (k & (1LL<<j)) u = par[u][j];
	}
	return u;
}

ll lca(ll u, ll v) {
	if (depth[u] < depth[v]) swap(u, v);
	u = kthAncestor(u, depth[u] - depth[v]);
	
	if (u == v) return u;
	
	for (ll j = LOG_N; j >= 0; j--) {
		if (par[u][j] != par[v][j]) {
			u = par[u][j];
			v = par[v][j];
		}
	}
	
	return par[u][0];
}

void init(int n, vector<int> p) {
	N = n;
	LOG_N = log2(n) + 1;
	
	adj.resize(n);
	par.resize(n, vll(LOG_N+1,0));
	st.resize(n);
	depth.resize(n, 0);
	
	for (ll u = 1; u < N; u++) {
		adj[u].emplace_back(p[u]);
		adj[p[u]].emplace_back(u);
	}
	
	dfs(0, 0);
	
	for (ll j = 1; j <= LOG_N; j++) {
		for (ll u = 0; u < N; u++) {
			par[u][j] = par[par[u][j-1]][j-1];
		}
	}
}

int findLCA(int k, vector<int> v)
{
	ll a, b;
	a = b = v[0];
	
	for (ll i = 1; i < k; i++) {
		if (st[a] > st[v[i]]) a = v[i];
		if (st[b] < st[v[i]]) b = v[i];
	}
	
	return lca(a, b);
}
