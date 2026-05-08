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
const long long MAX_N = 3e5;

//        _
//  _   _| |__
// | | | | '_ \
// | |_| | | | |
//  \__, |_| |_|
//  |___/         copyright

ll n, q, t = 0;
vll dist, startIdx, endIdx, depth;
vb enabled;
vvpll adj;

struct SegmentTree {
	struct Node {
		tll val = make_tuple(0, -INF, -1); ll lazy = 0;
		Node *lc = nullptr, *rc = nullptr;
		
		void apply(ll d) {
			get<0>(val) += d;
			lazy += d;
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
		if (node == nullptr || node->lazy == 0) return;
		if (tl != tr) {
			node->lc->apply(node->lazy);
			node->rc->apply(node->lazy);
		}
		node->lazy = 0;
	}
	
	void update(Node *&node, ll tl, ll tr, ll idx, tll v) {
		if (node == nullptr) return;
		push_lazy(node, tl, tr);
		if (tl == tr) {
			node->val = v;
			return;
		}
		ll tm = (tl + tr) / 2;
		if (idx <= tm) update(node->lc, tl, tm, idx, v);
		else update(node->rc, tm+1, tr, idx, v);
		node->val = max(node->lc->val, node->rc->val);
	}
	
	inline void update(ll idx, tll v) { update(root, 0, sz - 1, idx, v); }
	
	void range_update(Node *&node, ll tl, ll tr, ll l, ll r, ll d) {
		if (node == nullptr || tl > r || tr < l || tl > tr || l > r) return;
		push_lazy(node, tl, tr);
		if (tl >= l && tr <= r) return node->apply(d);
		ll tm = (tl + tr) / 2;
		range_update(node->lc, tl, tm, l, r, d);
		range_update(node->rc, tm+1, tr, l, r, d);
		node->val = max(node->lc->val, node->rc->val);
	}
	
	inline void range_update(ll l, ll r, ll d) { range_update(root, 0, sz - 1, l, r, d); }
	
	tll query(Node *&node, ll tl, ll tr, ll l, ll r) {
		if (node == nullptr || tl > r || tr < l || tl > tr || l > r) return make_tuple(-INF, -INF, -1);
		push_lazy(node, tl, tr);
		if (tl >= l && tr <= r) return node->val;
		ll tm = (tl + tr) / 2;
		return max(query(node->lc, tl, tm, l, r), query(node->rc, tm+1, tr, l, r));
	}
	
	inline tll query(ll l, ll r) { return query(root, 0, sz - 1, l, r); }
};

SegmentTree st(MAX_N);

void dfs(ll u, ll p, ll d=0) {
	dist[u] = d;
	startIdx[u] = t++;
	st.update(startIdx[u], make_tuple(0, dist[u], u));
	
	for (const auto &[v, w] : adj[u]) {
		if (v == p) continue;
		depth[v] = depth[u] + 1;
		dfs(v, u, d+w);
	}
	
	endIdx[u] = t - 1;
}

void solve() {
	cin >> n >> q;
	
	dist.resize(n);
	startIdx.resize(n);
	endIdx.resize(n);
	adj.resize(n);
	depth.resize(n);
	enabled.resize(n, false);
	
	for (ll i = 0; i < n - 1; i++) {
		ll u, v, l;
		cin >> u >> v >> l;
		adj[u].emplace_back(v, l);
		adj[v].emplace_back(u, l);
	}
	
	depth[0] = 0;
	dfs(0, -1);
	
	//cout << "done\n";
	
	while (q--) {
		ll type, u;
		cin >> type >> u;
		
		if (type == 1) {
			if (enabled[u]) {
				cout << -1 << "\n";
				continue;
			}
		
			tll res = st.query(startIdx[u], endIdx[u]);
			ll x = get<2>(res);
			enabled[x] = true;
			
			cout << x << "\n";
			
			st.range_update(startIdx[x], endIdx[x], -1);
		}
		else {
			st.range_update(startIdx[u], endIdx[u], 1);
			enabled[u] = false;
		}
	}
}	

int main() {

	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);
	
	solve();
	
	return 0;
}
