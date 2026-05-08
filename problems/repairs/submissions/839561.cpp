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

struct SegmentTree {
	struct Node {
		ll val = 0, lazyAdd = 0, lazySet = -INF;
		Node *lc = nullptr, *rc = nullptr;
		
		void applyAdd(ll d) {
			val += d;
			lazyAdd += d;
		}
		
		void applySet(ll d) {
			val = d;
			lazySet = d;
			lazyAdd = 0LL;
		}
	};
	
	Node *root = nullptr;
	ll sz;
	
	void build(Node *&node, ll tl, ll tr) {
		if (node == nullptr) node = new Node();
		if (tl == tr) return;
		ll tm = (tl + tr) / 2;
		build(node->lc, tl, tm);
		build(node->rc, tm+1, tr);
	}
	
	inline void build() { build(root, 0, sz - 1); }
	
	SegmentTree(ll _sz) : sz(_sz) { build(); }
	
	void push_lazy(Node *&node, ll tl, ll tr) {
		if (node == nullptr) return;
		if (tl != tr) {
			if (node->lazySet != -INF) {
				node->lc->applySet(node->lazySet);
				node->rc->applySet(node->lazySet);
				node->lazySet = -INF;
			}
			
			if (node->lazyAdd != 0) {
				node->lc->applyAdd(node->lazyAdd);
				node->rc->applyAdd(node->lazyAdd);
				node->lazyAdd = 0;
			}
		}
	}
	
	void addRange(Node *&node, ll tl, ll tr, ll l, ll r, ll d) {
		if (node == nullptr || tl > r || tr < l || tl > tr || l > r) return;
		push_lazy(node, tl, tr);
		if (tl >= l && tr <= r) return node->applyAdd(d);
		ll tm = (tl + tr) / 2;
		addRange(node->lc, tl, tm, l, r, d);
		addRange(node->rc, tm+1, tr, l, r, d);
	}
	
	inline void addRange(ll l, ll r, ll d) { addRange(root, 0, sz - 1, l, r, d); }
	
	void setRange(Node *&node, ll tl, ll tr, ll l, ll r, ll d) {
		if (node == nullptr || tl > r || tr < l || tl > tr || l > r) return;
		push_lazy(node, tl, tr);
		if (tl >= l && tr <= r) return node->applySet(d);
		ll tm = (tl + tr) / 2;
		setRange(node->lc, tl, tm, l, r, d);
		setRange(node->rc, tm+1, tr, l, r, d);
	}
	
	inline void setRange(ll l, ll r, ll d) { setRange(root, 0, sz - 1, l, r, d); }
	
	ll queryIdx(Node *&node, ll tl, ll tr, ll idx) {
		if (node == nullptr) return -INF;
		push_lazy(node, tl, tr);
		if (tl == tr) return node->val;
		ll tm = (tl + tr) / 2;
		if (idx <= tm) return queryIdx(node->lc, tl, tm, idx);
		return queryIdx(node->rc, tm+1, tr, idx);
	}
	
	inline ll queryIdx(ll idx) { return queryIdx(root, 0, sz - 1, idx); }
};

struct HLD {
	ll n, t = 0;
	vvll adj;
	vll par, sz, depth, largestChild, rt, stIdx, endIdx;
	SegmentTree st;
	
	void dfs1(ll u, ll p) {
		par[u] = p;
		for (const ll &v : adj[u]) {
			if (v == p) continue;
			depth[v] = depth[u] + 1;
			dfs1(v, u);
			sz[u] += sz[v];
			if (largestChild[u] == -1 || sz[largestChild[u]] < sz[v]) largestChild[u] = v;
		}
	}
	
	void dfs2(ll u) {
		stIdx[u] = t++;
		
		if (largestChild[u] != -1) {
			rt[largestChild[u]] = rt[u];
			dfs2(largestChild[u]);
		}
		
		for (const ll &v : adj[u]) {
			if (v == par[u] || v == largestChild[u]) continue;
			rt[v] = v;
			dfs2(v);
		}
		
		endIdx[u] = t-1;
	}
	
	void add_edge(ll u, ll v) {
		adj[u].emplace_back(v);
		adj[v].emplace_back(u);
	}
	
	HLD(ll _n) : n(_n), st(_n) {
		adj.resize(n);
		par.resize(n);
		sz.resize(n, 1LL);
		depth.resize(n);
		largestChild.resize(n, -1);
		rt.resize(n);
		stIdx.resize(n);
		endIdx.resize(n);
		
		depth[0] = 0;
		rt[0] = 0;
	}
	
	void build() {
		dfs1(0, 0);
		dfs2(0);
	}
	
	void kougeki(ll u, ll v, ll d) {
		while (rt[u] != rt[v]) {
			if (depth[rt[u]] < depth[rt[v]]) swap(u, v);
			st.addRange(stIdx[rt[u]], stIdx[u], d);
			u = par[rt[u]];
		}
		
		if (depth[u] > depth[v]) swap(u, v);
		st.addRange(stIdx[u], stIdx[v], d);
	}
	
	void shuuri(ll a, ll d) {
		st.setRange(stIdx[a], endIdx[a], d);
	}
	
	ll query(ll u) {
		return st.queryIdx(stIdx[u]);
	}
};	

void solve() {
	ll n, q;
	cin >> n >> q;
	
	HLD hld(n);
	
	for (ll i = 0; i < n - 1; i++) {
		ll u, v;
		cin >> u >> v;
		hld.add_edge(u, v);
	}
	
	hld.build();
	
	for (ll i = 0; i < q; i++) {
		ll type;
		cin >> type;
		
		if (type == 1) {
			ll u, v, d;
			cin >> u >> v >> d;
			hld.kougeki(u, v, d);
		}
		else if (type == 2) {
			ll a, d;
			cin >> a >> d;
			hld.shuuri(a, d);
		}
		else {
			ll u;
			cin >> u;
			cout << hld.query(u) << "\n";
		}
	}	
}

int main() {

	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);
	
	solve();
	
	return 0;
}
