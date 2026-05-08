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

struct Query {
	ll l, r, qIdx;
	Query(ll _l, ll _r, ll _qIdx) : l(_l), r(_r), qIdx(_qIdx) {}
};

ll n, q;
vb ans;
vll p, rorder;
vvll adj;
vector<vector<Query>> queries;

struct Node {
	bool val = false;
	ll sz = 0LL;
	Node *lc = nullptr, *rc = nullptr;
};

void insertNode(Node *&node, ll tl, ll tr, ll idx) {
	if (node == nullptr) node = new Node();
	if (tl == tr) {
		node->val = true;
		node->sz = 1LL;
		return;
	}
	ll tm = (tl + tr) / 2;
	if (idx <= tm) insertNode(node->lc, tl, tm, idx);
	else insertNode(node->rc, tm+1, tr, idx);
	node->sz = 0;
	node->val = false;
	if (node->lc != nullptr) {
		node->sz += node->lc->sz;
		node->val = (node->val || node->lc->val);
	}
	if (node->rc != nullptr) {
		node->sz += node->rc->sz;
		node->val = (node->val || node->rc->val);
	}
}

ll removeAnyNode(Node *&node, ll tl, ll tr) {
	if (node == nullptr) return -1LL;
	if (tl == tr) {
		node->val = false;
		node->sz = 0LL;
		return tl;
	}
	ll tm = (tl + tr) / 2;
	ll res;
	if (node->lc != nullptr && node->lc->val) res = removeAnyNode(node->lc, tl, tm);
	else res = removeAnyNode(node->rc, tm+1, tr);
	node->sz = 0;
	node->val = false;
	if (node->lc != nullptr) {
		node->sz += node->lc->sz;
		node->val = (node->val || node->lc->val);
	}
	if (node->rc != nullptr) {
		node->sz += node->rc->sz;
		node->val = (node->val || node->rc->val);
	}
	return res;
}

ll querySz(Node *&node) {
	if (node == nullptr) return 0LL;
	return node->sz;
}

bool queryRange(Node *&node, ll tl, ll tr, ll l, ll r) {
	if (node == nullptr || tl > r || tr < l || tl > tr || l > r) return false;
	if (tl >= l && tr <= r) return node->val;
	ll tm = (tl + tr) / 2;
	return (queryRange(node->lc, tl, tm, l, r) || queryRange(node->rc, tm+1, tr, l, r));
}

vector<Node*> dp;

void dfs(ll u, ll p) {
	ll largestChild = -1; ll largestSz = -1;
	//cout << "u: " << u << "\n";
	
	for (const ll &v : adj[u]) {
		if (v == p) continue;
		dfs(v, u);
		ll subtreeSz = querySz(dp[v]);
		if (subtreeSz > largestSz) {
			largestChild = v;
			largestSz = subtreeSz;
		}
	}
	
	if (largestChild == -1) {
		insertNode(dp[u], 0, n - 1, rorder[u]);
		//cout << "insertedNode\n";
		
		for (ll i = 0; i < queries[u].size(); i++) {
			ans[queries[u][i].qIdx] = queryRange(dp[u], 0, n - 1, queries[u][i].l, queries[u][i].r);
		}
		
		return;
	}
	
	swap(dp[u], dp[largestChild]);
	insertNode(dp[u], 0, n - 1, rorder[u]);
	
	for (const ll &v : adj[u]) {
		if (v == p || v == largestChild) continue;
		while (querySz(dp[v])) {
			ll idxToBeAdded = removeAnyNode(dp[v], 0, n - 1);
			insertNode(dp[u], 0, n - 1, idxToBeAdded);
			//cout << idxToBeAdded << "\n";
		}
	}
	
	for (ll i = 0; i < queries[u].size(); i++) {
		ans[queries[u][i].qIdx] = queryRange(dp[u], 0, n - 1, queries[u][i].l, queries[u][i].r);
	}
}

void solve() {
	cin >> n >> q;
	
	dp.resize(n, nullptr);
	ans.resize(q, true);
	queries.resize(n);
	adj.resize(n);
	p.resize(n);
	rorder.resize(n);
	
	for (ll i = 0; i < n - 1; i++) {
		ll u, v;
		cin >> u >> v;
		u--; v--;
		adj[u].emplace_back(v);
		adj[v].emplace_back(u);
	}
	
	for (ll i = 0; i < n; i++) {
		cin >> p[i];
		p[i]--;
	}
	for (ll i = 0; i < n; i++) rorder[p[i]] = i;
	
	for (ll i = 0; i < q; i++) {
		ll l, r, x;
		cin >> l >> r >> x;
		l--; r--; x--;
		queries[x].emplace_back(Query(l, r, i));
	}
	
	//cout << "hi\n";
	dfs(0, -1);
	
	for (ll i = 0; i < q; i++) {
		if (ans[i]) cout << "YES\n";
		else cout << "NO\n";
	}
}

int main() {

	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);
	
	solve();
	
	return 0;
}	
