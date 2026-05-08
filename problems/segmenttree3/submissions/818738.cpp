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
		ll offset = 0, gradient = 0;
		ll lazy_offset = 0, lazy_gradient = 0;
		Node *lc = nullptr, *rc = nullptr;
		
		void apply(ll tl, ll tr, ll doffset, ll dgradient) {
			offset += (tr-tl+1)*doffset;
			gradient += (tr-tl+1)*dgradient;
			lazy_offset += doffset;
			lazy_gradient += dgradient;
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
	
	void build() { build(root, 1, sz); }
	
	SegmentTree(ll _sz) : sz(_sz) { build(); }
	
	void push_lazy(Node *&node, ll tl, ll tr) {
		if (node == nullptr || (node->lazy_offset == 0 && node->lazy_gradient == 0)) return;
		if (tl != tr) {
			ll tm = (tl + tr) / 2;
			node->lc->apply(tl, tm, node->lazy_offset, node->lazy_gradient);
			node->rc->apply(tm+1, tr, node->lazy_offset, node->lazy_gradient);
		}
		node->lazy_offset = 0;
		node->lazy_gradient = 0;
	}
	
	void insertUpdate(Node *&node, ll tl, ll tr, ll l, ll r, ll d, ll top) {
		if (node == nullptr || tl > r || tr < l || tl > tr || l > r) return;
		push_lazy(node, tl, tr);
		if (tl >= l && tr <= r) {
			ll doffset = -(top-1)*d;
			ll dgradient = d;
			node->apply(tl, tr, doffset, dgradient);
			return;
		}
		ll tm = (tl + tr) / 2;
		insertUpdate(node->lc, tl, tm, l, r, d, top);
		insertUpdate(node->rc, tm+1, tr, l, r, d, top);
		node->offset = node->lc->offset + node->rc->offset;
		node->gradient = node->lc->gradient + node->rc->gradient;
	}
	
	void insertUpdate(ll l, ll r, ll d, ll top) {
		insertUpdate(root, 1, sz, l, r, d, top);
	}
	
	void removeUpdate(Node *&node, ll tl, ll tr, ll l, ll r, ll d, ll bottom) {
		if (node == nullptr || tl > r || tr < l || tl > tr || l > r) return;
		push_lazy(node, tl, tr);
		if (tl >= l && tr <= r) {
			ll doffset = bottom*d;
			ll dgradient = -d;
			node->apply(tl, tr, doffset, dgradient);
			return;
		}
		ll tm = (tl + tr) / 2;
		removeUpdate(node->lc, tl, tm, l, r, d, bottom);
		removeUpdate(node->rc, tm+1, tr, l, r, d, bottom);
		node->offset = node->lc->offset + node->rc->offset;
		node->gradient = node->lc->gradient + node->rc->gradient;
	}
	
	void removeUpdate(ll l, ll r, ll d, ll bottom) {
		removeUpdate(root, 1, sz, l, r, d, bottom);
	}
	
	ll query(Node *&node, ll tl, ll tr, ll l, ll r, ll curr_y) {
		if (node == nullptr || tl > r || tr < l || tl > tr || l > r) return 0LL;
		push_lazy(node, tl, tr);
		if (tl >= l && tr <= r) return (curr_y * node->gradient) + node->offset;
		ll tm = (tl + tr) / 2;
		return query(node->lc, tl, tm, l, r, curr_y) + query(node->rc, tm+1, tr, l, r, curr_y);
	}
	
	ll query(ll l, ll r, ll curr_y) {
		return query(root, 1, sz, l, r, curr_y);
	}
};

struct Update {
	ll t, b, l, r, k;
};

struct Query {
	ll t, b, l, r;
};

void solve() {
	ll n, u, q;
	cin >> n >> u >> q;
	
	vector<Update> updates(u);
	vector<Query> queries(q);
	
	SegmentTree st(n);
	
	for (ll i = 0; i < u; i++) {
		cin >> updates[i].t >> updates[i].b >> updates[i].l >> updates[i].r >> updates[i].k;
	}
	
	for (ll i = 0; i < q; i++) {
		cin >> queries[i].t >> queries[i].b >> queries[i].l >> queries[i].r;
	}
	
	vll updatesT(u); // i
	vll updatesB(u); // j
	vll queriesT(q); // k
	vll queriesB(q); // l
	
	vll ans(q, 0);
	
	iota(updatesT.begin(), updatesT.end(), 0);
	iota(updatesB.begin(), updatesB.end(), 0);
	iota(queriesT.begin(), queriesT.end(), 0);
	iota(queriesB.begin(), queriesB.end(), 0);
	
	sort(updatesT.begin(), updatesT.end(), [&](const ll &x, const ll &y){
		return updates[x].t < updates[y].t;
	});
	
	sort(updatesB.begin(), updatesB.end(), [&](const ll &x, const ll &y){
		return updates[x].b < updates[y].b;
	});
	
	sort(queriesT.begin(), queriesT.end(), [&](const ll &x, const ll &y){
		return queries[x].t < queries[y].t;
	});
	
	sort(queriesB.begin(), queriesB.end(), [&](const ll &x, const ll &y){
		return queries[x].b < queries[y].b;
	});
	
	ll i = 0, j = 0, k = 0, l = 0;
	
	for (ll y = 1; y <= n; y++) {
		while (k < q && queries[queriesT[k]].t == y) {
			ans[queriesT[k]] += -st.query(queries[queriesT[k]].l, queries[queriesT[k]].r, y-1);
			k++;
		}
		
		while (i < u && updates[updatesT[i]].t == y) {
			st.insertUpdate(updates[updatesT[i]].l, updates[updatesT[i]].r, updates[updatesT[i]].k, y);
			i++;
		}
	
		while (l < q && queries[queriesB[l]].b == y) {
			ans[queriesB[l]] += st.query(queries[queriesB[l]].l, queries[queriesB[l]].r, y);
			l++;
		}
		
		while (j < u && updates[updatesB[j]].b == y) {
			st.removeUpdate(updates[updatesB[j]].l, updates[updatesB[j]].r, updates[updatesB[j]].k, y);
			j++;
		}
	}
	
	for (ll i = 0; i < q; i++) cout << ans[i] << " ";
	cout << "\n";
}	


int main() {

	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);

	solve();
	
	return 0;
}
	
