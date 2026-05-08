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

struct Line {
	// y = mx + c
	ll m, c;
	Line() : m(0LL), c(INF) {}
	Line(ll _m, ll _c) : m(_m), c(_c) {}
	inline ll calc(ll x) { return m * x + c; }
};

struct LCT {
	struct Node {
		Line line;
		Node *lc = nullptr, *rc = nullptr;
	};
	
	Node *root = nullptr;
	ll mi, ma;
	
	void build(Node *&node, ll tl, ll tr) {
		if (node == nullptr) node = new Node();
		if (tl == tr) return;
		ll tm = (tl + tr) / 2;
		build(node->lc, tl, tm);
		build(node->rc, tm+1, tr);
	}
	
	LCT(ll _mi, ll _ma) : mi(_mi), ma(_ma) { build(root, mi, ma); }
	
	void insertLine(Node *&node, ll tl, ll tr, Line x) {
		if (node == nullptr) return;
		if (tl == tr) {
			if (node->line.calc(tl) > x.calc(tl)) swap(node->line, x);
			return;
		}
		
		if (x.calc(tl) < node->line.calc(tl)) swap(node->line, x);
		if (x.calc(tr) >= node->line.calc(tr)) return;
		
		ll tm = (tl + tr) / 2;
		if (node->line.calc(tm) <= x.calc(tm)) {
			insertLine(node->rc, tm+1, tr, x);
		}
		else {
			swap(node->line, x);
			insertLine(node->lc, tl, tm, x);
		}
	}
	
	void insertLine(Node *&node, ll tl, ll tr, ll l, ll r, Line x) {
		if (node == nullptr || tl > r || tr < l || tl > tr || l > r) return;
		if (tl >= l && tr <= r) return insertLine(node, tl, tr, x);
		ll tm = (tl + tr) / 2;
		insertLine(node->lc, tl, tm, l, r, x);
		insertLine(node->rc, tm+1, tr, l, r, x);
	}
	
	inline void insertLine(ll m, ll c, ll l, ll r) {
		Line x(m, c);
		insertLine(root, mi, ma, l, r, x);
	}
	
	ll query(Node *&node, ll tl, ll tr, ll x) {
		if (node == nullptr) return -INF;
		if (tl == tr) return node->line.calc(tl);
		ll tm = (tl + tr) / 2;
		if (x <= tm) return min(node->line.calc(x), query(node->lc, tl, tm, x));
		return min(node->line.calc(x), query(node->rc, tm+1, tr, x));
	}
	
	inline ll query(ll x) { return query(root, mi, ma, x); }
};

/*
 * Let dp[i] be the minimum total cost when considering the first i locations, given that dp[0] = 0
 * 
 *         i-1
 * dp[i] = min { dp[j] + (i-j)^2 }
 *         j=0
 * 
 *         i-1
 * dp[i] = min { (-2j) * i + (dp[j] + j^2) } + i^2
 *         j=0
 * 
 */

void solve() {
	ll n;
	cin >> n;
	
	vpll a(n+2);
	vll dp(n+2, 0);
	
	a[0].fi = 1000000000;
	a[0].se = 0;
	
	a[n+1].fi = 0;
	a[n+1].se = n+1;
	
	for (ll i = 1; i <= n; i++) {
		cin >> a[i].fi;
		a[i].se = i;
	}
	
	sort(a.begin(), a.end(), [](const pll &x, const pll &y){
		if (x.fi != y.fi) return x.fi > y.fi;
		return x.se < y.se;
	});
	
	LCT lichao(0, n+1);
	lichao.insertLine(0, 0, 1, n+1);
	
	for (ll i = 1; i <= n+1; i++) {
		ll idx = a[i].se;
		//cout << "idx: " << idx << "\n";
		dp[idx] = lichao.query(idx) + idx*idx;
		lichao.insertLine(-2*idx, dp[idx] + idx*idx, idx+1, n+1);
	}
	
	//for (ll i = 0; i <= n+1; i++) cout << dp[i] << " ";
	//cout << "\n";
	cout << dp[n+1] << "\n";
}	

int main() {

	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);
	
	solve();
	
	return 0;
}
