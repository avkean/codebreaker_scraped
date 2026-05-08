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

struct Minion {
	ll l, r, h;
};

ll n, m;
vll c, dp;
vector<Minion> minions;

struct SegmentTree {
	struct Node {
		ll val = 0LL, lazy = 0LL;
		Node *lc = nullptr, *rc = nullptr;
		
		void apply(ll k) {
			val += k;
			lazy += k;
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
		node->val = max(node->lc->val, node->rc->val);
	}
	
	void build() { build(root, 1, sz); }
	
	SegmentTree(ll _sz) : sz(_sz) { build(); }
	
	void push_lazy(Node *&node, ll tl, ll tr) {
		if (node == nullptr || node->lazy == 0LL) return;
		if (tl != tr) {
			node->lc->apply(node->lazy);
			node->rc->apply(node->lazy);
		}
		node->lazy = 0LL;
	}
	
	void update(Node *&node, ll tl, ll tr, ll l, ll r, ll k) {
		if (node == nullptr || tl > r || tr < l || tl > tr || l > r) return;
		push_lazy(node, tl, tr);
		if (tl >= l && tr <= r) return node->apply(k);
		ll tm = (tl + tr) / 2;
		update(node->lc, tl, tm, l, r, k);
		update(node->rc, tm+1, tr, l, r, k);
		node->val = max(node->lc->val, node->rc->val);
	}
	
	void update(ll l, ll r, ll k) { update(root, 1, sz, l, r, k); }
	
	ll query(Node *&node, ll tl, ll tr, ll l, ll r) {
		if (node == nullptr || tl > r || tr < l || tl > tr || l > r) return -INF;
		push_lazy(node, tl, tr);
		if (tl >= l && tr <= r) return node->val;
		ll tm = (tl + tr) / 2;
		return max(query(node->lc, tl, tm, l, r), query(node->rc, tm+1, tr, l, r));
	}
	
	ll query(ll l, ll r) { return query(root, 1, sz, l, r); }
};

void solve() {
	cin >> n >> m;
	
	c.resize(n+1, 0);
	dp.resize(n+1, 0);
	minions.resize(m);
	
	//cout << "hi\n";
	for (ll i = 1; i <= n; i++) cin >> c[i];
	
	for (ll i = 0; i < m; i++) {
		cin >> minions[i].l >> minions[i].r >> minions[i].h;
		minions[i].l++; minions[i].r++;
	}
	
	//cout << "hi\n";
	
	sort(minions.begin(), minions.end(), [](const Minion &x, const Minion &y){
		return x.r < y.r;
	});
	
	SegmentTree st(n);
	
	//cout << "hi\n";
	ll j = 0;
	for (ll i = 1; i <= n; i++) {
		dp[i] = dp[i-1];
		
		st.update(1, i, -c[i]);
		st.update(i, i, dp[i-1]);
		
		while (j < m && minions[j].r == i) {
			//cout << "j: " << j << "\n";
			st.update(1, minions[j].l, minions[j].h);
			j++;
		}
		
		dp[i] = max(dp[i], st.query(1, i));
	}
	
	cout << dp[n] << "\n";
}

int main() {

	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);
	
	solve();
	
	return 0;
}	

