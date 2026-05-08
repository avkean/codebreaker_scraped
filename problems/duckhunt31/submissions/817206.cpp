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
typedef pair<long long, long long> pll;
typedef tuple<long long, long long, long long> tll;
typedef tuple<long long, long long, long long, long long> qll;
typedef vector<int> vi;
typedef vector<vector<int> > vvi;
typedef vector<long long> vll;
typedef vector<vector<long long> > vvll;
typedef vector<pair<long long, long long> > vpll;
typedef vector<vector<pair<long long, long long> > > vvpll;
typedef vector<tuple<long long, long long, long long> > vtll;
typedef vector<bool> vb;
typedef vector<vector<bool> > vvb;
typedef map<ll, ll> mpll;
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
const long long MAX_ROOMS = 1000000000;
 
/*
//        _
//  _   _| |__
// | | | | '_ \
// | |_| | | | |
//  \__, |_| |_|
//  |___/         copyright
*/

ll n, m;
vll a, dp;

struct ST {
	struct Node {
		ll val = INF;
		Node *lc = nullptr, *rc = nullptr;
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
	
	void build(Node *&node, ll tl, ll tr, vll &a) {
		if (node == nullptr) node = new Node();
		if (tl == tr) {
			node->val = a[tl];
			return;
		}
		ll tm = (tl + tr) / 2;
		build(node->lc, tl, tm, a);
		build(node->rc, tm+1, tr, a);
		node->val = min(node->lc->val, node->rc->val);
	}
	
	void build(vll &a) { build(root, 0, sz - 1, a); }
	
	ST(ll _sz) : sz(_sz) { build(); }
	ST(ll _sz, vll &a) : sz(_sz) { build(a); }
	
	void update(Node *&node, ll tl, ll tr, ll idx, ll v) {
		if (node == nullptr) return;
		if (tl == tr) {
			node->val = v;
			return;
		}
		ll tm = (tl + tr) / 2;
		if (idx <= tm) update(node->lc, tl, tm, idx, v);
		else update(node->rc, tm+1, tr, idx, v);
		node->val = min(node->lc->val, node->rc->val);
	}
	
	void update(ll idx, ll v) { update(root, 0, sz - 1, idx, v); }
	
	ll query(Node *&node, ll tl, ll tr, ll l, ll r) {
		if (node == nullptr || tl > r || tr < l || tl > tr || l > r) return INF;
		if (tl >= l && tr <= r) return node->val;
		ll tm = (tl + tr) / 2;
		return min(query(node->lc, tl, tm, l, r), query(node->rc, tm+1, tr, l, r));
	}
	
	ll query(ll l, ll r) { return query(root, 0, sz - 1, l, r); }
};

void solve() {
	cin >> n >> m;
	
	a.resize(n+1); dp.resize(n+1, 0);
	for (ll i = 1; i <= n; i++) cin >> a[i];
	
	ST starr(n+1, a);
	ST stdp(n+1);
	ST stqueue(n+1);
	
	deque<qll> dq;
	ll l = 1;
	ll sum = 0;
	ll ans = INF;
	
	ll lq = 1, rq = 0;
	dp[0] = 0; stdp.update(0, 0);
	
	for (ll r = 1; r <= n; r++) {
		sum += a[r];
		
		ll new_l = r-1, new_mi = dp[r-1];
		while (!dq.empty() && get<0>(dq.back()) <= a[r]) {
			new_l = get<1>(dq.back());
			dq.pop_back(); rq--;
		}
		
		dq.emplace_back(a[r], new_l, r-1, new_mi); rq++;
		stqueue.update(rq, stdp.query(new_l, r-1) + a[r]);
		
		while (!dq.empty() && sum > m) {
			sum -= a[l];
			
			if (get<1>(dq.front()) == get<2>(dq.front())) {
				dq.pop_front();
				lq++;
			}
			else {
				get<1>(dq.front())++;
				get<3>(dq.front()) = stdp.query(get<1>(dq.front()), get<2>(dq.front()));
				stqueue.update(lq, get<3>(dq.front()) + get<0>(dq.front()));
			}
			
			l++;
		}
		
		dp[r] = stqueue.query(lq, rq);
		stdp.update(r, dp[r]);
	}
	
	cout << dp[n] << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);

    solve();

    return 0;
}

