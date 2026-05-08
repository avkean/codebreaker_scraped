#include "candies_ioi.h"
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

struct SegmentTree {
	struct Node {
		ll mi = 0, ma = 0, lazy = 0;
		Node *lc = nullptr, *rc = nullptr;
		
		void apply(ll d) {
			lazy += d;
			mi += d;
			ma += d;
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
	
	SegmentTree(ll _sz) : sz(_sz) { build(root, 0, sz - 1); }
	
	void push_lazy(Node *&node, ll tl, ll tr) {
		if (node == nullptr || node->lazy == 0) return;
		if (tl != tr) {
			node->lc->apply(node->lazy);
			node->rc->apply(node->lazy);
		}
		node->lazy = 0;
	}
	
	void update(Node *&node, ll tl, ll tr, ll l, ll r, ll d) {
		if (node == nullptr || tl > r || tr < l || tl > tr || l > r) return;
		push_lazy(node, tl, tr);
		if (tl >= l && tr <= r) return node->apply(d);
		ll tm = (tl + tr) / 2;
		update(node->lc, tl, tm, l, r, d);
		update(node->rc, tm+1, tr, l, r, d);
		node->mi = min(node->lc->mi, node->rc->mi);
		node->ma = max(node->lc->ma, node->rc->ma);
	}
	
	inline void update(ll l, ll r, ll d) { update(root, 0, sz - 1, l, r, d); }
	
	ll queryMx(Node *&node, ll tl, ll tr, ll l, ll r) {
		if (node == nullptr || tl > r || tr < l || tl > tr || l > r) return -INF;
		push_lazy(node, tl, tr);
		if (tl >= l && tr <= r) return node->ma;
		ll tm = (tl + tr) / 2;
		return max(queryMx(node->lc, tl, tm, l, r), queryMx(node->rc, tm+1, tr, l, r));
	}
	
	inline ll queryMx(ll l, ll r) { return queryMx(root, 0, sz - 1, l, r); }
	
	ll queryMi(Node *&node, ll tl, ll tr, ll l, ll r) {
		if (node == nullptr || tl > r || tr < l || tl > tr || l > r) return INF;
		push_lazy(node, tl, tr);
		if (tl >= l && tr <= r) return node->mi;
		ll tm = (tl + tr) / 2;
		return min(queryMi(node->lc, tl, tm, l, r), queryMi(node->rc, tm+1, tr, l, r));
	}
	
	inline ll queryMi(ll l, ll r) { return queryMi(root, 0, sz - 1, l, r); }
};

std::vector<int> distribute_candies(std::vector<int> c, std::vector<int> l,
                                    std::vector<int> r, std::vector<int> v) {
    ll n = c.size(); ll q = v.size();
    std::vector<int> s(n);
    
    SegmentTree st(q+1);
    
	vll orderL(q), orderR(q);
	iota(orderL.begin(), orderL.end(), 0);
	sort(orderL.begin(), orderL.end(), [&](const ll &x, const ll &y){
		return l[x] < l[y];
	});
	
	iota(orderR.begin(), orderR.end(), 0);
	sort(orderR.begin(), orderR.end(), [&](const ll &x, const ll &y){
		return r[x] < r[y];
	});
	
	ll j = 0, k = 0;
	
	for (ll i = 0; i < n; i++) {
		while (j < q && l[orderL[j]] == i) {
			st.update(orderL[j]+1, q, v[orderL[j]]);
			j++;
		}
		
		ll low = 1, high = q, mid;
		ll x = 1;
		
		while (low <= high) {
			mid = (low + high) / 2;
			
			ll mi = st.queryMi(mid, q);
			ll ma = st.queryMx(mid, q);
			
			if (ma - mi <= c[i]) {
				high = mid - 1;
				x = mid;
			}
			else {
				low = mid + 1;
			}
		}
		
		ll b = st.queryMx(x-1, x-1);
		ll ma = st.queryMx(x, q);
		ll mi = st.queryMi(x, q);
		ll lst = st.queryMi(q, q);
		
		//cout << b << "b " << ma << "ma " << mi << "mi " << lst << "lst\n";
		
		if (b > ma) {
			ma = c[i] - mi;
		}
		else if (b < mi) {
			mi = max(b, ma - c[i]);
		}
		
		s[i] = min((ll)c[i], max(0LL, lst - mi));
		
		while (k < q && r[orderR[k]] == i) {
			st.update(orderR[k]+1, q, -v[orderR[k]]);
			k++;
		}
	}
    
    return s;
}
