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
const long long MAX_DEPTH = 1e6;
 
//        _
//  _   _| |__
// | | | | '_ \
// | |_| | | | |
//  \__, |_| |_|
//  |___/         copyright

ll N, K;
vll l;

struct SegmentTree {
	struct Node {
		ll val = 0, lazy = 0;
		Node *lc = nullptr, *rc = nullptr;
		
		void apply(ll tl, ll tr, ll delta) {
			lazy += delta;
			val += (tr-tl+1) * delta;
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
	
	void build() { build(root, 0, sz - 1); }
	
	SegmentTree(ll _sz) : sz(_sz) { build(); }
	
	void push_lazy(Node *&node, ll tl, ll tr) {
		if (node == nullptr || node->lazy == 0) return;
		if (tl != tr) {
			ll tm = (tl + tr) / 2;
			node->lc->apply(tl, tm, node->lazy);
			node->rc->apply(tm+1, tr, node->lazy);
		}
		node->lazy = 0;
	}
	
	void update(Node *&node, ll tl, ll tr, ll l, ll r, ll delta) {
		if (node == nullptr || tl > r || tr < l || tl > tr || l > r) return;
		push_lazy(node, tl, tr);
		if (tl >= l && tr <= r) return node->apply(tl, tr, delta);
		ll tm = (tl + tr) / 2;
		update(node->lc, tl, tm, l, r, delta);
		update(node->rc, tm+1, tr, l, r, delta);
		node->val = node->lc->val + node->rc->val;
	}
	
	void update(ll l, ll r, ll delta) { update(root, 0, sz - 1, l, r, delta); }
	
	ll query(Node *&node, ll tl, ll tr, ll l, ll r) {
		if (node == nullptr || tl > r || tr < l || tl > tr || l > r) return 0LL;
		push_lazy(node, tl, tr);
		if (tl >= l && tr <= r) return node->val;
		ll tm = (tl + tr) / 2;
		return query(node->lc, tl, tm, l, r) + query(node->rc, tm+1, tr, l, r);
	}
	
	ll query(ll l, ll r) { return query(root, 0, sz - 1, l, r); }
	
	ll findKthNode(Node *&node, ll tl, ll tr, ll curr_sum, ll k) {
		if (node == nullptr) return -1;
		push_lazy(node, tl, tr);
		if (tl == tr) return tl;
		ll tm = (tl + tr) / 2;
		if (curr_sum + node->lc->val < k) return findKthNode(node->rc, tm+1, tr, curr_sum + node->lc->val, k);
		return findKthNode(node->lc, tl, tm, curr_sum, k);
	}
	
	ll findKthNode(ll k) {
		return findKthNode(root, 0, sz - 1, 0, k);
	}
};

void solve() {
	cin >> N >> K;
	
	l.resize(N);
	for (ll i = 0; i < N; i++) cin >> l[i];
	sort(l.begin(), l.end(), greater<ll>());
	
	SegmentTree st(MAX_DEPTH);
	st.update(0, 0, 1);
	
	ll ans = INF;
	
	for (ll i = 0; i < N; i++) {
		ll found = 0;
		if (i != 0) found = st.findKthNode(1);
		
		st.update(found, found, -1);
		
		//cout << "found: " << found << "\n";
		
		ll left = (l[i]-1)/2;
		ll right = (l[i]-1) - left;
		
		//cout << left << " " << right << "\n"; 
		
		//cout << found+2 << " " << left+found+1 << "\n";
		//cout << found+2 << " " << right+found+1 << "\n";
		
		st.update(found+2, left+found+1, 1);
		st.update(found+2, right+found+1, 1);
		
		if (st.query(0, MAX_DEPTH-1) >= K) {
			//cout << st.findKthNode(K) << "\n";
			ans = min(ans, st.findKthNode(K));
		}
	}
	
	if (ans != INF) cout << ans << "\n";
	else cout << -1 << "\n";
}	

int main() {

	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);

	solve();
	
	return 0;
}
	
