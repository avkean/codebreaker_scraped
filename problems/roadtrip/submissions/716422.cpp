#include <bits/stdc++.h>

using namespace std;
typedef long long int ll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef long double ld;
//#define mp make_pair
#define pb push_back
#define eb emplace_back
#define ti tuple<ll,ll,ll>
#define vi vector<int>
#define ff first 
#define ss second
#define rep(i,a,b) for(ll i=(a); i<(b); i++)
#define repd(i,a,b) for(ll i=(a)-1; i!=(b)-1; i--)
#define all(x) x.begin(),x.end()
#define sz(a) ((int) (a).size())
#define me(a, x) memset(a, x, sizeof(a))
#define nl '\n'
#define cma <<','<<
//ll mod = 998244353;
ll inf = 1e18;
const int maxn = 1e6+5;
const ll lg = 20;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
inline ld gen_random(ld l, ld r) {
    return uniform_real_distribution<ld>(l, r)(rng);
}


int main() {
    ios::sync_with_stdio(0);
	cin.tie(0);
	
	int n, t, f;
	cin >> n >> t >> f;
	
	vector<vector<int>> costs(n);
	vector<vector<pii>> adj(n);
	
	rep(i, 0, t) {
		int u, v, w;
		cin >> u >> v >> w;
		adj[u].emplace_back(v, -w);
		adj[v].emplace_back(u, -w);
	}
	rep(i, 0, f) {
		int u, v, w;
		cin >> u >> v >> w;
		adj[u].emplace_back(v, w);
		adj[v].emplace_back(u, w);
	}
	
	int ans = 0;
	auto dfs = [&](auto self, int u, int p) -> void {
		costs[u].push_back(0);
		for(auto [v, w] : adj[u]){
			if(v == p) continue;
			self(self, v, u);
			costs[u].push_back(costs[v][0] + w);
		}	
		sort(all(costs[u]), greater<int>());
		
		ans = max(ans, costs[u][0]);
		if (sz(costs[u]) > 0) {
			ans = max(ans, costs[u][0] + costs[u][1]); 	
		}
	};
	
	dfs(dfs, 0, -1);
	cout << ans;
	
	
}

/*
5 1 3
0 2 1
0 1 2
2 3 2
2 4 3




*/