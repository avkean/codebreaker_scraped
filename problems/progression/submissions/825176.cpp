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
const long long MAX_N = 3e5;
 
//        _
//  _   _| |__
// | | | | '_ \
// | |_| | | | |
//  \__, |_| |_|
//  |___/         copyright

struct Chunk {
	ll leftSlope = INF, rightSlope = INF;
	int leftCnt = 0, rightCnt = 0, mxCnt = 0, chunkSz = 0;
	
	void display() {
		cout << "leftSlope: " << leftSlope << "\n";
		cout << "rightSlope: " << rightSlope << "\n";
		cout << "leftCnt: " << leftCnt << "\n";
		cout << "rightCnt: " << rightCnt << "\n";
		cout << "mxCnt: " << mxCnt << "\n";
		cout << "chunkSz: " << chunkSz << "\n";
	}
	
	inline void setDefault() {
		leftSlope = INF, rightSlope = INF, leftCnt = 0, rightCnt = 0, mxCnt = 0, chunkSz = 0;
	}
};

struct Node {
	Chunk c;
	ll lazySet = INF, lazyAdd = 0;
	ll sumSlope = 0;
	
	void applySet(ll d) {
		lazyAdd = 0;
		lazySet = d;

		c.leftSlope = c.rightSlope = d;
		c.leftCnt = c.rightCnt = c.mxCnt = c.chunkSz;
		
		sumSlope = (d * c.chunkSz);
	}
	
	void applyAdd(ll d) {
		lazyAdd += d;
		c.leftSlope += d;
		c.rightSlope += d;
		sumSlope += (d * c.chunkSz);
	}
};

static Node st[4 * MAX_N];

Chunk tempChunk;

struct SegmentTree {
	ll sz;
	
	void mergeChunks(Chunk &mergedChunk, const Chunk &leftChunk, const Chunk &rightChunk) {
		if (leftChunk.chunkSz == 0) {
			mergedChunk = rightChunk;
			return;
		}
		
		if (rightChunk.chunkSz == 0) {
			mergedChunk = leftChunk;
			return;
		}
		
		mergedChunk.leftSlope = leftChunk.leftSlope;
		mergedChunk.rightSlope = rightChunk.rightSlope;
		mergedChunk.leftCnt = leftChunk.leftCnt;
		mergedChunk.rightCnt = rightChunk.rightCnt;
		mergedChunk.mxCnt = max(leftChunk.mxCnt, rightChunk.mxCnt);
		mergedChunk.chunkSz = leftChunk.chunkSz + rightChunk.chunkSz;
		
		if (leftChunk.rightSlope == rightChunk.leftSlope) {
			int newMergedCnt = leftChunk.rightCnt + rightChunk.leftCnt;
			mergedChunk.mxCnt = max(mergedChunk.mxCnt, newMergedCnt);
			
			if (leftChunk.rightCnt == leftChunk.chunkSz) {
				mergedChunk.leftCnt = newMergedCnt;
			}
			
			if (rightChunk.leftCnt == rightChunk.chunkSz) {
				mergedChunk.rightCnt = newMergedCnt;
			}
		}
	}
	
	void build(ll node, ll tl, ll tr, vll &a) {
		st[node].c.chunkSz = (tr-tl+1);
		if (tl == tr) {
			st[node].c.leftSlope = st[node].c.rightSlope = st[node].sumSlope = a[tl+1] - a[tl];
			st[node].c.leftCnt = st[node].c.rightCnt = st[node].c.mxCnt = 1LL;
			return;
		}
		ll tm = (tl + tr) / 2;
		build(node*2, tl, tm, a);
		build(node*2+1, tm+1, tr, a);
		mergeChunks(st[node].c, st[node*2].c, st[node*2+1].c);
		st[node].sumSlope = st[node*2].sumSlope + st[node*2+1].sumSlope;
	}
	
	inline void build(vll &a) { build(1, 0, sz - 1, a); }
	
	void push_lazy(ll node, ll tl, ll tr) {
		if (st[node].lazyAdd == 0 && st[node].lazySet == INF) return;
		
		if (tl != tr) {
			if (st[node].lazySet != INF) {
				st[node*2].applySet(st[node].lazySet);
				st[node*2+1].applySet(st[node].lazySet);
			}
			
			if (st[node].lazyAdd != 0) {
				st[node*2].applyAdd(st[node].lazyAdd);
				st[node*2+1].applyAdd(st[node].lazyAdd);
			}
		}
		
		st[node].lazySet = INF;
		st[node].lazyAdd = 0;
	}
	
	SegmentTree(ll _sz, vll &a) : sz(_sz) { build(a); }
	
	Chunk query(ll node, ll tl, ll tr, ll l, ll r) {
		tempChunk.setDefault();
		if (tl > r || tr < l) return tempChunk;
		push_lazy(node, tl, tr);
		if (tl >= l && tr <= r) {
			return st[node].c;
		}
		ll tm = (tl + tr) / 2;
		Chunk leftQueryChunk = query(node*2, tl, tm, l, r);
		Chunk rightQueryChunk = query(node*2+1, tm+1, tr, l, r);
		mergeChunks(tempChunk, leftQueryChunk, rightQueryChunk);
		return tempChunk;
	}
	
	inline Chunk query(ll l, ll r) { return query(1, 0, sz - 1, l, r); }
	
	void rangeAdd(ll node, ll tl, ll tr, ll l, ll r, ll d) {
		if (tl > r || tr < l || tl > tr || l > r) return;
		push_lazy(node, tl, tr);
		if (tl >= l && tr <= r) return st[node].applyAdd(d);
		ll tm = (tl + tr) / 2;
		rangeAdd(node*2, tl, tm, l, r, d);
		rangeAdd(node*2+1, tm+1, tr, l, r, d);
		mergeChunks(st[node].c, st[node*2].c, st[node*2+1].c);
		st[node].sumSlope = st[node*2].sumSlope + st[node*2+1].sumSlope;
	}
	
	inline void rangeAdd(ll l, ll r, ll d) { rangeAdd(1, 0, sz - 1, l, r, d); }
	
	void rangeSet(ll node, ll tl, ll tr, ll l, ll r, ll d) {
		if (tl > r || tr < l || tl > tr || l > r) return;
		push_lazy(node, tl, tr);
		if (tl >= l && tr <= r) return st[node].applySet(d);
		ll tm = (tl + tr) / 2;
		rangeSet(node*2, tl, tm, l, r, d);
		rangeSet(node*2+1, tm+1, tr, l, r, d);
		mergeChunks(st[node].c, st[node*2].c, st[node*2+1].c);
		st[node].sumSlope = st[node*2].sumSlope + st[node*2+1].sumSlope;
	}
	
	inline void rangeSet(ll l, ll r, ll d) { rangeSet(1, 0, sz - 1, l, r, d); }
	
	ll querySumSlope(ll node, ll tl, ll tr, ll l, ll r) {
		if (tl > r || tr < l || tl > tr || l > r) return 0LL;
		push_lazy(node, tl, tr);
		if (tl >= l && tr <= r) return st[node].sumSlope;
		ll tm = (tl + tr) / 2;
		return querySumSlope(node*2, tl, tm, l, r) + querySumSlope(node*2+1, tm+1, tr, l, r);
	}
	
	inline ll querySumSlope(ll idx) { return querySumSlope(1, 0, sz - 1, 0, idx-1); }
};

void solve() {
	ll n, q;
	cin >> n >> q;
	
	vll a(n);
	for (ll i = 0; i < n; i++) cin >> a[i];
	
	if (n == 1) {
		while (q--) {
			ll type;
			cin >> type;
			if (type == 1) {
				ll l, r, s, c;
				cin >> l >> r >> s >> c;
			}
			else if (type == 2) {
				ll l, r, s, c;
				cin >> l >> r >> s >> c;
			}
			else {
				ll l, r;
				cin >> l >> r;
				cout << "1\n";
			}
		}
		return;
	}
	
	SegmentTree st(n-1, a);
	
	ll base = a[0];
	
	for (ll i = 0; i < q; i++) {
		ll type;
		cin >> type;
		// add S + (i - L) * C for all L <= i <= R
		if (type == 1) {
			ll l, r, s, c;
			cin >> l >> r >> s >> c;
			l--; r--;
			
			if (l > 0) {
				st.rangeAdd(l-1, l-1, s);
			}
			else base += s;
			
			if (r < n - 1) {
				st.rangeAdd(r, r, -(s + (r-l) * c));
			}
			
			st.rangeAdd(l, r-1, c);
		}
		// set S + (i - L) * C for all L <= i <= R
		else if (type == 2) {
			ll l, r, s, c;
			cin >> l >> r >> s >> c;
			l--; r--;
			
			ll leftborder, rightborder;
			
			if (l > 0) leftborder = st.querySumSlope(l-1) + base;
			if (r < n - 1) rightborder = st.querySumSlope(r+1) + base;
			
			if (l > 0) {
				ll delta = s - leftborder;
				st.rangeSet(l-1, l-1, delta);
			}
			else base = s;
			
			if (r < n - 1) {
				ll delta = rightborder - (s + (r-l) * c);
				st.rangeSet(r, r, delta);
			}
	
			st.rangeSet(l, r-1, c);
		}
		else {
			ll l, r;
			cin >> l >> r;
			l--; r--;
			
			if (l == r) {
				cout << "1\n";
				continue;
			}
			
			Chunk resChunk = st.query(l, r-1);
			cout << resChunk.mxCnt + 1 << "\n";
			//resChunk.display();
		}
	}
}

int main() {

	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);
	
	solve();
	
	return 0;
}
