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
const long long MAX_N = 2e5;
 
//        _
//  _   _| |__
// | | | | '_ \
// | |_| | | | |
//  \__, |_| |_|
//  |___/         copyright

#define k 5LL

ll n, q;
string a[MAX_N];
ll idx[4 * MAX_N], lazy[4 * MAX_N];
ll vals[4 * MAX_N][k];

ll findSum(const string &s) {
	ll sum = 0;
	for (const char &c : s) sum += c - '0';
	return sum;
}

void build(ll node, ll tl, ll tr) {
	if (tl == tr) {
		string s = a[tl];
		for (ll j = 0; j < k; j++) {
			//cout << s << "\n";
			vals[node][j] = stoll(s);
			ll next = findSum(s);
			s = to_string(next);
		}
		return;
	}
	ll tm = (tl + tr) / 2;
	build(node*2, tl, tm);
	build(node*2+1, tm+1, tr);
}

void build() { build(1, 0, n - 1); }

void push_lazy(ll node, ll tl, ll tr) {
	if (lazy[node] == 0) return;
	if (tl != tr) {
		lazy[node*2] += lazy[node];
		lazy[node*2+1] += lazy[node]; 
		
		idx[node*2] += lazy[node]; idx[node*2] = min(idx[node*2], k-1);
		idx[node*2+1] += lazy[node]; idx[node*2+1] = min(idx[node*2+1], k-1);
	}
	lazy[node] = 0;
}

void update(ll node, ll tl, ll tr, ll l, ll r, ll d) {
	if (tl > r || tr < l || tl > tr || l > r) return;
	push_lazy(node, tl, tr);
	if (tl >= l && tr <= r) {
		lazy[node] += d;
		idx[node] += d; idx[node] = min(idx[node], k-1);
		return;
	}
	ll tm = (tl + tr) / 2;
	update(node*2, tl, tm, l, r, d);
	update(node*2+1, tm+1, tr, l, r, d);
}

void update(ll l, ll r, ll d) { update(1, 0, n - 1, l, r, d); }

ll query(ll node, ll tl, ll tr, ll x) {
	push_lazy(node, tl, tr);
	if (tl == tr) {
		return vals[node][idx[node]];
	}
	ll tm = (tl + tr) / 2;
	if (x <= tm) return query(node*2, tl, tm, x);
	return query(node*2+1, tm+1, tr, x);
}

ll query(ll x) { return query(1, 0, n - 1, x); }

void solve() {
	fill(idx, idx+4*MAX_N, 0);
	fill(lazy, lazy+4*MAX_N, 0);
	
	cin >> n >> q;
	
	for (ll i = 0; i < n; i++) {
		cin >> a[i];
	}
	
	build();
	
	while (q--) {
		ll type;
		cin >> type;
		
		if (type == 1) {
			ll l, r;
			cin >> l >> r;
			update(--l, --r, 1LL);
		}
		else {
			ll x;
			cin >> x;
			cout << query(--x) << "\n";
		}
	}
}	

int main() {

	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);
	
	solve();
	
	return 0;
}
