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

struct Query {
	ll type, l, r, a, d;
};

ll n, q, x;
vll a; vector<Query> queries;

struct ST {
	struct Node {
		ll lazy = -1;
		ll cnt0 = 0, cnt1 = 0;
		Node *lc = nullptr, *rc = nullptr;
		
		void apply(ll tl, ll tr, ll d) {
			lazy = d;
			if (d == 0) {
				cnt0 = (tr-tl+1);
				cnt1 = 0;
			}
			else {
				cnt1 = (tr-tl+1);
				cnt0 = 0;
			}
		}
	};
	
	Node *root = nullptr; ll sz, mid;
	
	void build(Node *&node, ll tl, ll tr) {
		if (node == nullptr) node = new Node();
		if (tl == tr) {
			if (a[tl-1] >= mid) node->cnt1++;
			else node->cnt0++;
			return;
		}
		
		ll tm = (tl + tr) / 2;
		
		build(node->lc, tl, tm);
		build(node->rc, tm+1, tr);
		
		node->lazy = -1;
		node->cnt0 = node->lc->cnt0 + node->rc->cnt0;
		node->cnt1 = node->lc->cnt1 + node->rc->cnt1;
	}
	
	void build() { build(root, 1, sz); }
	
	ST(ll _sz, ll _mid) : sz(_sz), mid(_mid) { build(); }
	
	void push_lazy(Node *&node, ll tl, ll tr) {
		if (node->lazy == -1) return;
		if (tl != tr) {
			ll tm = (tl + tr) / 2;
			node->lc->apply(tl, tm, node->lazy);
			node->rc->apply(tm+1, tr, node->lazy);
		}
		node->lazy = -1;
	}
	
	void update(Node *&node, ll tl, ll tr, ll l, ll r, ll v) {
		if (node == nullptr || tl > r || tr < l || tl > tr || l > r) return;
		
		push_lazy(node, tl, tr);
		
		if (tl >= l && tr <= r) {
			node->apply(tl, tr, v);
			return;
		}
		
		ll tm = (tl + tr) / 2;
		
		update(node->lc, tl, tm, l, r, v);
		update(node->rc, tm+1, tr, l, r, v);
		
		node->cnt0 = node->lc->cnt0 + node->rc->cnt0;
		node->cnt1 = node->lc->cnt1 + node->rc->cnt1;
	}
	
	void update(ll l, ll r, ll v) { update(root, 1, sz, l, r, v); }
	
	pll query(Node *&node, ll tl, ll tr, ll l, ll r) {
		if (node == nullptr || tl > r || tr < l || tl > tr || l > r) return make_pair(0, 0);
		
		push_lazy(node, tl, tr);
		
		if (tl >= l && tr <= r) return make_pair(node->cnt0, node->cnt1);
		
		ll tm = (tl + tr) / 2;
		
		auto [c0l, c1l] = query(node->lc, tl, tm, l, r);
		auto [c0r, c1r] = query(node->rc, tm+1, tr, l, r);
		
		return make_pair(c0l+c0r, c1l+c1r);
	}
	
	pll query(ll l, ll r) { return query(root, 1, sz, l, r); }
};

ll ceilDiv(ll a, ll b) {
	ll ans = (a / b);
	if ((a%b)!=0 && (((a%b)>0) == (b>0))) return ans+1;
	return ans;
}

ll floorDiv(ll a, ll b) {
	ll ans = (a / b);
	if ((a%b)!=0 && (((a%b)>0) != (b>0))) return ans-1;
	return ans;
}

void solve() {
	cin >> n >> q >> x;
	
	a.resize(n);
	queries.resize(q);
	
	for (ll i = 0; i < n; i++) cin >> a[i];
	
	for (ll i = 0; i < q; i++) {
		cin >> queries[i].type;
		
		if (queries[i].type == 1 || queries[i].type == 2) {
			cin >> queries[i].l >> queries[i].r;
		}
		else {
			cin >> queries[i].l >> queries[i].r >> queries[i].a >> queries[i].d;
		}
	}
		
	ll low = -1e10, high = 1e10, mid, ans = -1e10;
	
	while (low <= high) {
		mid = (low + high) / 2;
		
		ST st(n, mid);
		
		//auto [cnt0, cnt1] = st.query(1, n);
		//cout << "cnt0: " << cnt0 << ", " << cnt1 << "\n";
		
		for (ll i = 0; i < q; i++) {
			if (queries[i].type == 1) {
				auto [cnt0, cnt1] = st.query(queries[i].l, queries[i].r);
				st.update(queries[i].l, queries[i].l + cnt0 - 1, 0);
				st.update(queries[i].l + cnt0, queries[i].r, 1);
			}
			else if (queries[i].type == 2) {
				auto [cnt0, cnt1] = st.query(queries[i].l, queries[i].r);
				st.update(queries[i].l, queries[i].l + cnt1 - 1, 1);
				st.update(queries[i].l + cnt1, queries[i].r, 0);
			}
			else {
				if (queries[i].d > 0) {
					ll iNeeded = ceilDiv(mid - queries[i].a, queries[i].d) + queries[i].l;
					iNeeded = min(iNeeded, queries[i].r+1);
					iNeeded = max(iNeeded, queries[i].l);
					st.update(queries[i].l, min(iNeeded-1, queries[i].r), 0);
					st.update(max(queries[i].l, iNeeded), queries[i].r, 1);
				}
				else if (queries[i].d < 0) {
					ll iNeeded = floorDiv(mid - queries[i].a, queries[i].d) + queries[i].l + 1;
					iNeeded = min(iNeeded, queries[i].r+1);
					iNeeded = max(iNeeded, queries[i].l);
					st.update(queries[i].l, min(iNeeded-1, queries[i].r), 1);
					st.update(max(queries[i].l, iNeeded), queries[i].r, 0);
				}
				else {
					if (queries[i].a >= mid) st.update(queries[i].l, queries[i].r, 1);
					else st.update(queries[i].l, queries[i].r, 0);
				}
			}
			
			//auto [cnt0, cnt1] = st.query(1, n);
			//cout << "cnt0: " << cnt0 << ", " << cnt1 << "\n";
		}
		
		//cout << "mid: " << mid << "\n";
		//auto [cnt0, cnt1] = st.query(x, x);
		//cout << "cnt0: " << cnt0 << ", " << cnt1 << "\n";
		
		//cout << "res: " << st.query(x, x).fi << " " << st.query(x, x).se << "\n";
		
		if (st.query(x, x).se == 1) {
			ans = mid;
			low = mid + 1;
		}
		else {
			high = mid - 1;
		}
	}
	
	cout << ans << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);

    solve();

    return 0;
}

