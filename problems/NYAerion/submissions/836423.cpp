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

ll n, m, q, LOG_N;
vvll adj;
vll rep, depth, par;
char s[24];

inline void fastReadLL(long long &x) {
    x = 0;
    int c = getchar_unlocked();
    while (c < '0') c = getchar_unlocked();
    while (c >= '0') {
        x = x * 10 + (c - '0');
        c = getchar_unlocked();
    }
}

inline void fastWriteLL(long long x) {
    int n = 0;
    if (x == 0) {
        putchar_unlocked('0');
        putchar_unlocked('\n');
        return;
    }
    while (x) {
        s[n++] = char('0' + x % 10);
        x /= 10;
    }
    while (n--) putchar_unlocked(s[n]);
    putchar_unlocked('\n');
}

ll find_rep(ll u) {
	if (rep[u] == u) return u;
	return rep[u] = find_rep(rep[u]);
}

void unite(ll u, ll v) {
	ll rep_u = find_rep(u);
	ll rep_v = find_rep(v);
	
	if (rep_u == rep_v) return;
	
	if (depth[rep_u] > depth[rep_v]) swap(rep_u, rep_v);
	rep[rep_v] = rep_u;
}

void dfs(ll u, ll p) {
	par[u] = p;
	for (const ll &v : adj[u]) {
		if (v == p) continue;
		depth[v] = depth[u] + 1;
		dfs(v, u);
	}
}

void solve() {
	fastReadLL(n); fastReadLL(m); fastReadLL(q);
	
	adj.resize(n);
	par.resize(n, 0);
	rep.resize(n);
	depth.resize(n, 0LL);
	
	iota(rep.begin(), rep.end(), 0);
	
	ll u, v;
	for (ll i = 0; i < m; i++) {
		fastReadLL(u); fastReadLL(v);
		u--; v--;
		adj[u].emplace_back(v);
		adj[v].emplace_back(u);
	}
	
	dfs(0, 0);
	
	while (q--) {
		fastReadLL(u); fastReadLL(v);
		u--; v--;
		
		ll ans = 0;
		
		while ((u = find_rep(u)) != (v = find_rep(v))) {
			//cout << "u: " << u << ", v: " << v << "\n";
			if (depth[u] < depth[v]) swap(u,v);
			ans++;
			unite(u, par[u]);
		}
		
		fastWriteLL(ans);
	}
	
}

int main() {

	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);
	
	solve();
	
	return 0;
}
