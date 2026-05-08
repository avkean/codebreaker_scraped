#include <bits/stdc++.h>

using namespace std;
typedef long long int ll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef long double ld;
//#define mp make_pair
#define pb push_back
#define eb emplace_back
#define vi vector<ll>
#define vii vector<pair<int,int>>
#define ti tuple<ll,ll,ll>
#define ff first 
#define ss second
#define rep(i,a,b) for(ll i=(a); i<(b); i++)
#define all(x) x.begin(),x.end()
#define sz(a) ((int) (a).size())
#define nl '\n'
#define cma <<','<<
//ll mod = 1e9+7;
ll inf = 1e18;
const ll maxn = 1e5+5;
ll mod = 998244353;

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	
	int n, m;
	cin >> n >> m;
	
	vector<vector<pll>> adj(n);
	
	rep(i, 0, m){
		int u, v, d;
		cin >> u >> v >> d;
		u--; v--;
		adj[u].emplace_back(v, d);
		adj[v].emplace_back(u, d);
	}
	
	auto get = [&](int u) {
		vector<ll> d(n, inf);
		priority_queue<pll, vector<pll>, greater<pll>> pq;
		
		d[u] = 0;
		pq.emplace(0, u);
		
		while (!pq.empty()) {
			auto [dist, v] = pq.top();
			pq.pop();
			if (dist > d[v]) continue;
			
			for (auto [w, l] : adj[v]) {
				if (d[v] + l < d[w]) {
					d[w] = d[v] + l;
					pq.emplace(d[w], w);
				}
			}
		}
		ll sum = accumulate(all(d), 0LL);
		return sum;
	};
	
	ll ans = 0;
	rep(i, 0, n) {
		ans = max(ans, get(i));
	}
	cout << ans;
	

}

/*

*/

