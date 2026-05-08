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

struct grade {
	ll a, b, c;
};

struct SegmentTreeA {
	struct Node {
		ll cnt = 0;
		grade g;
		Node *lc = nullptr, *rc = nullptr;
	};
	
	Node *root = nullptr;
	ll sz;
	
	void build(Node *&node, ll tl, ll tr, vll &order, vector<grade> &students) {
		if (node == nullptr) node = new Node();
		if (tl == tr) {
			node->cnt = 1;
			node->g = students[order[tl]];
			return;
		}
		ll tm = (tl + tr) / 2;
		build(node->lc, tl, tm, order, students);
		build(node->rc, tm+1, tr, order, students);
		node->g = node->rc->g;
		node->cnt = node->lc->cnt + node->rc->cnt;
	}
	
	void build(vll &order, vector<grade> &students) { build(root, 0, sz - 1, order, students); }
	
	SegmentTreeA(ll _sz, vll &order, vector<grade> &students) : sz(_sz) {
		build(root, 0, sz - 1, order, students);
	}
	
	void disableStudent(Node *&node, ll tl, ll tr, ll idx) {
		if (node == nullptr) return;
		if (tl == tr) {
			node->cnt = 0;
			return;
		}
		ll tm = (tl + tr) / 2;
		if (idx <= tm) disableStudent(node->lc, tl, tm, idx);
		else disableStudent(node->rc, tm+1, tr, idx);
		node->cnt = node->lc->cnt + node->rc->cnt;
	}
	
	void disableStudent(ll idx) { disableStudent(root, 0, sz - 1, idx); }
	
	ll queryGrade(Node *&node, ll tl, ll tr, grade x) {
		if (node == nullptr) return -1;
		if (tl == tr) return tl;
		ll tm = (tl + tr) / 2;
		if (node->lc->g.a < x.a) return queryGrade(node->rc, tm+1, tr, x);
		else return queryGrade(node->lc, tl, tm, x);
	}
	
	ll queryGrade(grade x) { return queryGrade(root, 0, sz - 1, x); }
	
	ll queryCnt(Node *&node, ll tl, ll tr, ll l, ll r) {
		if (node == nullptr || tl > r || tr < l || tl > tr || l > r) return 0LL;
		if (tl >= l && tr <= r) return node->cnt;
		ll tm = (tl + tr) / 2;
		return queryCnt(node->lc, tl, tm, l, r) + queryCnt(node->rc, tm+1, tr, l, r);
	}
	
	ll queryCnt(ll l, ll r) {
		return queryCnt(root, 0, sz - 1, l, r);
	}
};

struct SegmentTreeB {
	struct Node {
		ll cnt = 0;
		grade g;
		Node *lc = nullptr, *rc = nullptr;
	};
	
	Node *root = nullptr;
	ll sz;
	
	void build(Node *&node, ll tl, ll tr, vll &order, vector<grade> &students) {
		if (node == nullptr) node = new Node();
		if (tl == tr) {
			node->cnt = 1;
			node->g = students[order[tl]];
			return;
		}
		ll tm = (tl + tr) / 2;
		build(node->lc, tl, tm, order, students);
		build(node->rc, tm+1, tr, order, students);
		node->g = node->rc->g;
		node->cnt = node->lc->cnt + node->rc->cnt;
	}
	
	void build(vll &order, vector<grade> &students) { build(root, 0, sz - 1, order, students); }
	
	SegmentTreeB(ll _sz, vll &order, vector<grade> &students) : sz(_sz) {
		build(root, 0, sz - 1, order, students);
	}
	
	void disableStudent(Node *&node, ll tl, ll tr, ll idx) {
		if (node == nullptr) return;
		if (tl == tr) {
			node->cnt = 0;
			return;
		}
		ll tm = (tl + tr) / 2;
		if (idx <= tm) disableStudent(node->lc, tl, tm, idx);
		else disableStudent(node->rc, tm+1, tr, idx);
		node->cnt = node->lc->cnt + node->rc->cnt;
	}
	
	void disableStudent(ll idx) { disableStudent(root, 0, sz - 1, idx); }
	
	ll queryGrade(Node *&node, ll tl, ll tr, grade x) {
		if (node == nullptr) return -1;
		if (tl == tr) return tl;
		ll tm = (tl + tr) / 2;
		if (node->lc->g.b < x.b) return queryGrade(node->rc, tm+1, tr, x);
		else return queryGrade(node->lc, tl, tm, x);
	}
	
	ll queryGrade(grade x) { return queryGrade(root, 0, sz - 1, x); }
	
	ll queryCnt(Node *&node, ll tl, ll tr, ll l, ll r) {
		if (node == nullptr || tl > r || tr < l || tl > tr || l > r) return 0LL;
		if (tl >= l && tr <= r) return node->cnt;
		ll tm = (tl + tr) / 2;
		return queryCnt(node->lc, tl, tm, l, r) + queryCnt(node->rc, tm+1, tr, l, r);
	}
	
	ll queryCnt(ll l, ll r) {
		return queryCnt(root, 0, sz - 1, l, r);
	}
};

void solve() {
	ll n, q;
	cin >> n >> q;
	
	vector<grade> students(n);
	vector<grade> queries(q);
	
	for (ll i = 0; i < n; i++) {
		cin >> students[i].a >> students[i].b;
		students[i].c = students[i].a + students[i].b;
	}
	
	for (ll i = 0; i < q; i++) {
		cin >> queries[i].a >> queries[i].b >> queries[i].c;
		queries[i].c = max(queries[i].c, queries[i].a + queries[i].b);
	}
	
	vll orderQC(q), orderA(n), orderB(n), orderC(n);
	iota(orderQC.begin(), orderQC.end(), 0);
	sort(orderQC.begin(), orderQC.end(), [&](const ll &x, const ll &y){
		return queries[x].c < queries[y].c; 
	});
	
	iota(orderA.begin(), orderA.end(), 0);
	sort(orderA.begin(), orderA.end(), [&](const ll &x, const ll &y) {
		return students[x].a < students[y].a;
	});
	
	iota(orderB.begin(), orderB.end(), 0);
	sort(orderB.begin(), orderB.end(), [&](const ll &x, const ll &y) {
		return students[x].b < students[y].b;
	});
	
	iota(orderC.begin(), orderC.end(), 0);
	sort(orderC.begin(), orderC.end(), [&](const ll &x, const ll &y) {
		return students[x].c < students[y].c;
	});
	
	vector<grade> studentsSortedA(n), studentsSortedB(n);
	for (ll i = 0; i < n; i++) {
		studentsSortedA[i] = students[orderA[i]];
		studentsSortedB[i] = students[orderB[i]];
	}
	
	SegmentTreeA stA(n, orderA, students);
	SegmentTreeB stB(n, orderB, students);
	
	vll ans(q);
	
	vll rorderA(n), rorderB(n);
	for (ll i = 0; i < n; i++) {
		rorderA[orderA[i]] = i;
		rorderB[orderB[i]] = i;
	}
	
	struct CompA {
		bool operator()(const grade &x, const grade &y) const {
			return x.a < y.a;
		}
	};
	
	struct CompB {
		bool operator()(const grade &x, const grade &y) const {
			return x.b < y.b;
		}
	};
	
	ll j = 0;
	ll cnt = n;
	for (ll i = 0; i < q; i++) {
		while (j < n && queries[orderQC[i]].c > students[orderC[j]].c) {
			stA.disableStudent(rorderA[orderC[j]]);
			stB.disableStudent(rorderB[orderC[j]]);
			j++; cnt--;
		}
		
		ll idxA = lower_bound(studentsSortedA.begin(), studentsSortedA.end(), queries[orderQC[i]], CompA()) - studentsSortedA.begin() - 1;
		ll idxB = lower_bound(studentsSortedB.begin(), studentsSortedB.end(), queries[orderQC[i]], CompB()) - studentsSortedB.begin() - 1;
		
		ans[orderQC[i]] = cnt - stA.queryCnt(0, idxA) - stB.queryCnt(0, idxB);
	}
	
	for (ll i = 0; i < q; i++) cout << ans[i] << "\n";
}	

int main() {

	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);
	
	solve();
	
	return 0;
}
	
