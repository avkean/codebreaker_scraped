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

struct SegmentTree {
	struct Node {
		ll val = 0;
		Node *lc = nullptr, *rc = nullptr;
	};
	
	ll sz; Node *root = nullptr;
	
	void build(Node *&node, ll tl, ll tr) {
		if (node == nullptr) node = new Node();
		if (tl == tr) return;
		ll tm = (tl + tr) / 2;
		build(node->lc, tl, tm);
		build(node->rc, tm+1, tr);
	}
	
	inline void build() { build(root, 0, sz - 1); } 
	
	SegmentTree(ll _sz) : sz(_sz) { build(); }
	
	ll query(Node *&node, ll tl, ll tr, ll l, ll r) {
		if (node == nullptr || tl > r || tr < l || tl > tr || l > r) return -INF;
		if (tl >= l && tr <= r) return node->val;
		ll tm = (tl + tr) / 2;
		return max(query(node->lc, tl, tm, l, r), query(node->rc, tm+1, tr, l, r)); 
	}
	
	inline ll query(ll l, ll r) { return query(root, 0, sz - 1, l, r); }
	
	void update(Node *&node, ll tl, ll tr, ll idx, ll v) {
		if (node == nullptr) return;
		if (tl == tr) {
			node->val = max(node->val, v);
			return;
		}
		ll tm = (tl + tr) / 2;
		if (idx <= tm) update(node->lc, tl, tm, idx, v);
		else update(node->rc, tm+1, tr, idx, v);
		node->val = max(node->lc->val, node->rc->val);
	}
	
	inline void update(ll idx, ll v) { update(root, 0, sz - 1, idx, v); }
};

void solve() {
	ll h, w, n;
	cin >> h >> w >> n;
	
	SegmentTree st(h);
	vpll points(n);
	
	for (ll i = 0; i < n; i++) {
		cin >> points[i].fi >> points[i].se;
		points[i].fi--; points[i].se--;
	}
	
	sort(points.begin(), points.end(), [](const pll &a, const pll &b){
		if (a.se == b.se) return a.fi > b.fi;
		return a.se > b.se;
	});
	
	for (ll i = 0; i < n; i++) {
		ll res = st.query(points[i].fi, h-1);
		st.update(points[i].fi, res+1);
	}
	
	cout << st.query(0, h-1) << "\n";
}	

int main() {

	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);
	
	solve();
	
	return 0;
}
