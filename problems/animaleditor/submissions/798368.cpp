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
 
const long long INF = 1000000000000000067;
const long long M1 = 998244353;
const long long M2 = 1000000007;
const long long M3 = 1000000009;
const long long MAX_N = 5000;
const long long MAX_MASK = 32;

/*
//        _
//  _   _| |__
// | | | | '_ \
// | |_| | | | |
//  \__, |_| |_|
//  |___/         copyright
*/

mt19937_64 rng(67);

struct Treap {
	struct Node {
		ll priority, val, lazy = 0, lazyFlip = 0, sz;
		Node *lc = nullptr, *rc = nullptr;
		Node (const char &_val) : val(_val - 'a'), priority(rng()), sz(1LL) {}
		void apply(ll delta) {
			delta %= 26;
			lazy += delta; lazy %= 26;
			val += delta; val %= 26;
		}
		void applyFlip() {
			lazyFlip ^= 1;
			swap(lc, rc);
		}
	};
	
	Node *root = nullptr;
	 
	ll sz(Node *node) { return node ? node->sz : 0LL; }
	void recalcSz(Node *&node) { node->sz = 1 + sz(node->lc) + sz(node->rc); }
	
	void prop(Node *node) {
		if (!node) return;
		if (node->lazy == 0 && node->lazyFlip == 0) return;
		if (node->lc != nullptr) node->lc->apply(node->lazy);
		if (node->rc != nullptr) node->rc->apply(node->lazy);
		if (node->lazyFlip == 1) {
			if (node->lc != nullptr) node->lc->applyFlip();
			if (node->rc != nullptr) node->rc->applyFlip();
		}
		node->lazy = 0; node->lazyFlip = 0;
	}

	void merge(Node *&par, Node *x, Node *y) {
		if (x == nullptr || y == nullptr) {
			par = ((x != nullptr) ? x : y);
			return;
		}
	
		if (x->priority > y->priority) {
			prop(x);
			par = x;
			merge(x->rc, x->rc, y);
		}
		else {
			prop(y);
			par = y;
			merge(y->lc, x, y->lc);
		}
		
		recalcSz(par);
	}
	
	void split(Node *par, Node *&x, Node *&y, ll idx) {
		if (!par) {
			x = y = nullptr;
			return;
		}
		
		prop(par);
		
		if (sz(par->lc)+1 <= idx) {
			split(par->rc, par->rc, y, idx-sz(par->lc)-1);
			x = par;
		}
		else {
			split(par->lc, x, par->lc, idx);
			y = par;
		}
		
		recalcSz(par);
	}
	
	void build(const string &s) {
		for (int i = 0; i < s.size(); i++) {
			Node *temp = new Node(s[i]);
			merge(root, root, temp);
		}
	}
	
	void query1(ll l, ll r, ll pos) {
		Node *treap1, *treap2, *treap3, *treap4;
		split(root, treap1, treap2, l);
		split(treap2, treap3, treap4, (r-l+1));
		merge(root, treap1, treap4);
		
		Node *treap5, *treap6;
		split(root, treap5, treap6, pos+1);
		merge(root, treap5, treap3);
		merge(root, root, treap6);
	}
	
	void query2(ll l, ll r, ll c) {
		Node *treap1 = nullptr, *treap2 = nullptr, *treap3 = nullptr, *treap4 = nullptr;
		split(root, treap1, treap2, l);
		split(treap2, treap3, treap4, (r-l+1));
		
		if (treap3) treap3->apply(c);
		
		merge(root, treap1, treap3);
		merge(root, root, treap4);
	}
	
	void query3(ll l, ll r) {
		Node *treap1 = nullptr, *treap2 = nullptr, *treap3 = nullptr, *treap4 = nullptr;
		split(root, treap1, treap2, l);
		split(treap2, treap3, treap4, (r-l+1));
		
		if (treap3) treap3->applyFlip();
		
		merge(root, treap1, treap3);
		merge(root, root, treap4);
	}
	
	void dfs(Node *node, string &res) {
		prop(node);
		if (node->lc) dfs(node->lc, res);
		res += (char)(node->val + 'a');
		if (node->rc) dfs(node->rc, res);
	}
	
	string to_str() {
		string res = "";
		dfs(root, res);
		return res;
	}
};

void solve() {
	string s;
	cin >> s;
	
	Treap treap;
	treap.build(s);
	
	//cout << "Treap built.\n";
	
	ll q;
	cin >> q;
	
	while (q--) {
		ll type;
		cin >> type;
		
		if (type == 1) {
			//cout << "Query1\n";
			ll l, r, pos;
			cin >> l >> r >> pos;
			l--; r--; pos--;
			treap.query1(l, r, pos);
			//cout << treap.to_str() << "\n";
		}
		else if (type == 2) {
			//cout << "Query2\n";
			ll l, r, c;
			cin >> l >> r >> c;
			l--; r--;
			treap.query2(l, r, c);
			//cout << treap.to_str() << "\n";
		}
		else {
			//cout << "Query3\n";
			ll l, r;
			cin >> l >> r;
			l--; r--;
			treap.query3(l, r);
			//cout << treap.to_str() << "\n";
		}
	}
	
	cout << treap.to_str() << "\n";
}

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);
	
	solve();
	
	return 0;
}
