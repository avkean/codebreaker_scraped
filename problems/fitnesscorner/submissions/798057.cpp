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

/*
//        _
//  _   _| |__
// | | | | '_ \
// | |_| | | | |
//  \__, |_| |_|
//  |___/         copyright
*/

ll n;
vvll adj;
vb inTree, vis;
vll sz, depth;

void dfs(ll u, ll p) {
	sz[u] = 1;
	vis[u] = false;
	for (const ll &v : adj[u]) {
		if (v == p || inTree[v]) continue;
		dfs(v, u);
		sz[u] += sz[v];
	}
}

void makeCentroidTree() {
	queue<pll> q;
	q.emplace(0, -1);
	
	while (!q.empty()) {
		auto [u, p] = q.front();
		q.pop();
		
		dfs(u, p);
		
		ll subtreeSz = sz[u];
		
		while (true) {
			ll largestChild = -1;
			for (const ll &v : adj[u]) {
				if (v == p || inTree[v] || vis[v]) continue;
				if (largestChild == -1 || sz[largestChild] < sz[v]) {
					largestChild = v;
				}
			}
			if (largestChild == -1 || sz[largestChild] * 2 <= subtreeSz) break;
			vis[u] = true;
			u = largestChild;
		}
		
		inTree[u] = true;
		if (p != -1) depth[u] = depth[p] + 1;
		else depth[u] = 0;
		
		for (const ll &v : adj[u]) {
			if (v == p || inTree[v]) continue;
			q.emplace(v, u);
		}
	}
}

void solve() {
	cin >> n;
	adj.resize(n);
	inTree.assign(n, false);
	sz.resize(n); depth.resize(n);
	vis.resize(n);
	
	for (ll i = 0; i < n - 1; i++) {
		ll u, v;
		cin >> u >> v;
		adj[--u].emplace_back(--v);
		adj[v].emplace_back(u);
	}
	
	makeCentroidTree();
	
	for (ll i = 0; i < n; i++) {
		if (depth[i] + 'A' > 'Z') {
			cout << "Impossible!\n";
			return;
		}
	}
	
	for (ll i = 0; i < n; i++) {
		cout << (char) (depth[i] + 'A') << " ";
	}
	cout << "\n";
}

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);
	
	solve();
	
	return 0;
}