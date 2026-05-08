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

ll n, q;

struct Query {
	ll l, r, ans;
	Query() : l(-1), r(-1), ans(-1) {}
	Query(ll _l, ll _r, ll _ans) : l(_l), r(_r), ans(_ans) {}
};

vector<Query> queries;

struct SegmentTree {
	struct Node {
		pll val; ll lazy = 0;
		Node *lc = nullptr, *rc = nullptr;
		
		void apply(ll d) {
			val.fi += d;
			lazy += d;
		}
	};
	
	Node *root = nullptr;
	ll sz;
	
	void build(Node *&node, ll tl, ll tr) {
		if (node == nullptr) node = new Node();
		if (tl == tr) {
			node->val.fi = 0;
			node->val.se = tl;
			return;
		}
		ll tm = (tl + tr) / 2;
		build(node->lc, tl, tm);
		build(node->rc, tm+1, tr);
		node->val = min(node->lc->val, node->rc->val);
	}
	
	void build() { build(root, 0, sz - 1); }
	
	SegmentTree(ll _sz) : sz(_sz) { build(); }
	
	void push_lazy(Node *&node, ll tl, ll tr) {
		if (node == nullptr || node->lazy == 0) return;
		if (tl != tr) {
			node->lc->apply(node->lazy);
			node->rc->apply(node->lazy);
		}
		node->lazy = 0LL;
	}
	
	void update(Node *&node, ll tl, ll tr, ll l, ll r, ll d) {
		if (node == nullptr || tl > r || tr < l || tl > tr || l > r) return;
		push_lazy(node, tl, tr);
		if (tl >= l && tr <= r) return node->apply(d);
		ll tm = (tl + tr) / 2;
		update(node->lc, tl, tm, l, r, d);
		update(node->rc, tm+1, tr, l, r, d);
		node->val = min(node->lc->val, node->rc->val);
	}
	
	void update(ll l, ll r, ll d) { update(root, 0, sz - 1, l, r, d); }
	
	pll query(Node *&node, ll tl, ll tr, ll l, ll r) {
		if (node == nullptr || tl > r || tr < l || tl > tr || l > r) return make_pair(INF, -1);
		push_lazy(node, tl, tr);
		if (tl >= l && tr <= r) return node->val;
		ll tm = (tl + tr) / 2;
		return min(query(node->lc, tl, tm, l, r), query(node->rc, tm+1, tr, l, r));
	}
	
	pll query(ll l, ll r) { return query(root, 0, sz - 1, l, r); }
};

pll findIntersection(pll r1, pll r2) {
	return make_pair(max(r1.fi, r2.fi), min(r1.se, r2.se));
}

void solve() {
	cin >> n >> q;
	
	queries.resize(q);
	SegmentTree st(n);
	
	vll ans(n, -1);
	
	for (ll i = 0; i < q; i++) {
		cin >> queries[i].l >> queries[i].r >> queries[i].ans;
		st.update(queries[i].l, queries[i].r, 1LL);
	}
	
	sort(queries.begin(), queries.end(), [](const Query &x, const Query &y){
		return x.ans < y.ans;
	});
	
	ll j = 0;
	for (ll i = 0; i < n; i++) {
		pll currRange = make_pair(0, n-1);
		while (j < q && queries[j].ans <= i) {
			st.update(queries[j].l, queries[j].r, -1LL);
			currRange = findIntersection(currRange, make_pair(queries[j].l, queries[j].r));
			j++;
		}
		
		pll res = st.query(currRange.fi, currRange.se);
		
		if (res.fi != 0) {
			for (ll i = 0; i < n; i++) cout << -1 << " ";
			cout << "\n";
			return;
		}
		
		ans[res.se] = i;
		st.update(res.se, res.se, INF);
	}
	
	for (ll i = 0; i < n; i++) cout << ans[i] << " ";
	cout << "\n";
}

int main() {

	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);
	
	solve();
	
	return 0;
}
