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

//        _
//  _   _| |__
// | | | | '_ \
// | |_| | | | |
//  \__, |_| |_|
//  |___/         copyright

ll n;
vvll adj;	
vector<mpll> dp1, dp2;
vll stan, ans;

void dfs(ll u, ll p) {
	
	ll largestChild = -1;
	for (const ll &v : adj[u]) {
		if (v == p) continue;
		dfs(v, u);
		if (largestChild == -1 || dp1[largestChild].size() < dp1[v].size()) largestChild = v;
	}
	
	if (largestChild == -1) {
		dp1[u][stan[u]]++;
		dp2[u][1] += stan[u];
		ans[u] = stan[u];
		return;
	}
	
	swap(dp1[u], dp1[largestChild]);
	swap(dp2[u], dp2[largestChild]);
	
	// dp1[u]: stan[u] --> cnt
	// dp2[u]: cnt --> stan[v1] + stan[v2] + stan[v3] + ... where dp1[u][stan[vi]] == cnt
	dp1[u][stan[u]]++;
	dp2[u][dp1[u][stan[u]]] += stan[u];
	
	for (const ll &v : adj[u]) {
		if (v == p || v == largestChild) continue;
		for (auto it = dp1[v].begin(); it != dp1[v].end(); it++) {
			auto [curr_stan, curr_cnt] = *it;
			dp2[u][dp1[u][curr_stan]] -= curr_stan;
			dp1[u][curr_stan] += curr_cnt;
			dp2[u][dp1[u][curr_stan]] += curr_stan;
		}
	}
	
	auto it = dp2[u].end();
	it--;
	
	ans[u] = it->second;
}

void solve() {
	cin >> n;
	
	stan.resize(n);
	adj.resize(n);
	ans.resize(n);
	dp1.resize(n);
	dp2.resize(n);
	
	for (ll i = 0; i < n; i++) cin >> stan[i];
	
	for (ll i = 0; i < n - 1; i++) {
		ll u, v;
		cin >> u >> v;
		u--; v--;
		adj[u].emplace_back(v);
		adj[v].emplace_back(u);
	}
	
	dfs(0, -1);
	
	for (ll i = 0; i < n; i++) cout << ans[i] << " ";
	cout << "\n";
}	

int main() {

	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);
	
	solve();
	
	return 0;
}
