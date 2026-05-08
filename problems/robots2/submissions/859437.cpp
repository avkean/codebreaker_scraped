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
typedef long double ld;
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

ll h, w, q, LOG_H;
vll spCell, l, r, nxt;
vvll par;
// spCell --> special cells column to row

void solve() {
	cin >> h >> w;
	LOG_H = log2(h) + 1;
	
	spCell.resize(w+2);
	l.resize(h+2);
	r.resize(h+2);
	nxt.resize(h+2);
	par.resize(h+2, vll(LOG_H+1, h+1));
	
	for (ll i = 1; i <= w; i++) cin >> spCell[i];
	
	// Let l[i] be defined as the highest row that robot i can reach with any colouring.
	// Let r[i] be defined as the lowest row that robot i can reach with any colouring.
	
	iota(l.begin(), l.end(), 0);
	iota(r.begin(), r.end(), 0);
	
	for (ll i = w; i >= 1; i--) {
		l[spCell[i]] = min({l[spCell[i]-1], spCell[i]-1, l[spCell[i]]});
		r[spCell[i]] = max({r[spCell[i]+1], spCell[i]+1, r[spCell[i]]});
		
		//cout << spCell[i] << " " << l[spCell[i]] << " " << r[spCell[i]] << "\n";
	}
	
	// Let j be the largest index s.t. r[i] >= l[j] for some i.
	// Let nxt[i] = j+1 for all i --> computable using two pointers
	
	ll ptr1 = 1, ptr2 = 1;
	
	// Computing next[i]:
	while (ptr1 <= h) {
		while (ptr2 < h && l[ptr2+1] <= r[ptr1]) ptr2++;
		nxt[ptr1] = ptr2+1;
		par[ptr1][0] = nxt[ptr1];
		ptr1++;
	}
	nxt[h+1] = h+1;
	
	/*
	cout << "l: " << "\n";
	for (ll i = 1; i <= h; i++) cout << l[i] << " ";
	cout << "\n";
	
	cout << "r: " << "\n";
	for (ll i = 1; i <= h; i++) cout << r[i] << " ";
	cout << "\n";
	*/
	
	for (ll j = 1; j <= LOG_H; j++) {
		for (ll i = 1; i <= h; i++) {
			par[i][j] = par[par[i][j-1]][j-1];
		}
	}
	
	cin >> q;
	
	while (q--) {
		ll a, b;
		cin >> a >> b;
		
		ll ans = 0;
		for (ll j = LOG_H; j >= 0; j--) {
			if (par[a][j] <= b) {
				ans += (1LL<<j);
				a = par[a][j];
			}
		}
		
		cout << ++ans << "\n";
	}
}

int main() {

	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);
	
	solve();
	
	return 0;
}
