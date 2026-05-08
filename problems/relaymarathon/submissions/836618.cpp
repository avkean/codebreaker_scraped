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

ll n, m, k;
vvpll adj;
vpll minDist1, minDist2, minDist3;
vb special;

void solve() {
	cin >> n >> m >> k;
	
	adj.resize(n);
	special.resize(n, false);
	minDist1.resize(n, make_pair(INF, -1)); minDist2.resize(n, make_pair(INF, -1)); minDist3.resize(n, make_pair(INF, -1));
	
	for (ll i = 0; i < m; i++) {
		ll u, v, w;
		cin >> u >> v >> w;
		u--; v--;
		adj[u].emplace_back(v, w);
		adj[v].emplace_back(u, w);
	}
	
	for (ll i = 0; i < k; i++) {
		ll u;
		cin >> u;
		u--;
		special[u] = true;
	}
	
	priority_queue<tll, vector<tll>, greater<tll>> pq;
	for (ll i = 0; i < n; i++) {
		if (!special[i]) continue;
		pq.emplace(0, i, i);
		minDist1[i].fi = 0LL;
		minDist1[i].se = i;
	}
	
	while (!pq.empty()) {
		auto [dist, u, source] = pq.top();
		pq.pop();
		
		if (minDist3[u].fi < dist) continue;
		
		for (const auto &[v, w]: adj[u]) {
			if (dist + w > minDist3[v].fi) continue;
			
			if (dist + w <  minDist1[v].fi) {
				minDist3[v] = minDist2[v];
				minDist2[v] = minDist1[v];
				
				minDist1[v].fi = dist + w;
				minDist1[v].se = source;
			}
			else if (minDist1[v].se == source) continue;
			else if (dist + w < minDist2[v].fi) {
				minDist3[v] = minDist2[v];
				
				minDist2[v].fi = dist + w;
				minDist2[v].se = source;
			}
			else if (minDist2[v].se == source) continue;
			else {
				minDist3[v].fi = dist + w;
				minDist3[v].se = source;
			}
			
			pq.emplace(dist+w, v, source);
		}
	}
	
	priority_queue<tll, vector<tll>, greater<tll>> pq2;
	
	for (ll u = 0; u < n; u++) {
		if (!special[u]) continue;
		
		auto [w1, v1] = minDist2[u];
		auto [w2, v2] = minDist3[u];
		
		pq2.emplace(w1, min(u, v1), max(u, v1));
		pq2.emplace(w2, min(u, v2), max(u, v2));
	}
	
	vtll a;
	
	while (!pq2.empty()) {
		auto grp = pq2.top();
		pq2.pop();
		a.emplace_back(grp);
	}
	
	/*
	for (ll i = 0; i < a.size(); i++) {
		cout << "w: " << get<0>(a[i]) << ", u: " << get<1>(a[i]) << ", v: " << get<2>(a[i]) << "\n";
	}
	*/
	
	bool b = false;
	ll ans;
	
	priority_queue<tll, vector<tll>, greater<tll>> pq3;
	
	pq3.emplace(get<0>(a[0]) + get<0>(a[1]), 0, 1);
	
	while (!b && !pq3.empty()) {
		auto [k, l, r] = pq3.top();
		pq3.pop();
		
		if (get<1>(a[l]) == get<1>(a[r]) || get<2>(a[l]) == get<1>(a[r]) || get<1>(a[l]) == get<2>(a[r]) || get<2>(a[l]) == get<2>(a[r])) {
			if (l != r-1) pq3.emplace(get<0>(a[l+1]) + get<0>(a[r]), l+1, r);
			pq3.emplace(get<0>(a[l]) + get<0>(a[r+1]), l, r+1);
			continue;
		}
		
		b = true;
		ans = k;
	}
	
	cout << ans << "\n";
}

int main() {

	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);
	
	solve();
	
	return 0;
}
