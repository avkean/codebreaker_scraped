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

ll n;
vll a, subtreeSz, dp;
vll ans;
vvll adj;

void dfs(ll u, ll p) {
	for (const ll &v : adj[u]) {
		if (v == p) continue;
		dfs(v, u);
		subtreeSz[u] += subtreeSz[v];
		dp[u] += dp[v];
	}
	
	dp[u] += (a[u] ^ a[p]) * subtreeSz[u];
}

void dfs2(ll u, ll p) {
	for (const ll &v : adj[u]) {
		if (v == p) continue;
		
		//    u
		//   / \
		//  v  ..
		
		// subtreeSz[u] = n
		// subtreeSz[v] = smtg
		
		
		//    v
		//   / \
		//  u  ..
		
		// subtreeSz[u] = n - subtreeSz[v]
		// subtreeSz[v] = n
		// new dp[u] = old dp[
		
		ll oldSubtreeSzU = subtreeSz[u];
		ll oldSubtreeSzV = subtreeSz[v];

		dp[u] -= (a[v] ^ a[u]) * oldSubtreeSzV;
		dp[u] -= dp[v];

		subtreeSz[u] = n - subtreeSz[v];
		subtreeSz[v] = n;
		
		dp[v] += dp[u];
		dp[v] += (a[v] ^ a[u]) * subtreeSz[u];
		
		ans[v] = dp[v];
		
		dfs2(v, u);
		
		dp[v] -= (a[v] ^ a[u]) * subtreeSz[u];
		dp[v] -= dp[u];
		
		subtreeSz[u] = oldSubtreeSzU;
		subtreeSz[v] = oldSubtreeSzV;
		
		dp[u] += dp[v];
		dp[u] += (a[v] ^ a[u]) * oldSubtreeSzV;
		
	}
}

void solve() {
	cin >> n;
	
	a.resize(n);
	subtreeSz.resize(n, 1LL);
	dp.resize(n, 0LL);
	ans.resize(n);
	adj.resize(n);
	
	for (ll i = 0; i < n; i++) cin >> a[i];
	
	for (ll i = 0; i < n - 1; i++) {
		ll u, v;
		cin >> u >> v;
		u--; v--;
		adj[u].emplace_back(v);
		adj[v].emplace_back(u);
	}
	
	dfs(0, 0);
	
	ans[0] = dp[0];
	
	dfs2(0, 0);
	
	for (ll u = 0; u < n; u++) cout << ans[u] << " ";
	cout << "\n";
}

int main() {

	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);
	
	solve();
	
	return 0;
}	
