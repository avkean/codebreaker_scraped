#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll,ll>;
using vll = vector<ll>;
#define fi first
#define se second
#define REP(i,a,n) for (long long i = (a); i <= (n); i++)
#define REVREP(i,n,a) for (long long i = (n); i >= (a); i--)
#define MASK(i) (1LL << (i)) // returns 2^i
#define INF LLONG_MAX/4
#define LOG 22LL
vector<vector<ll>> par;
vector<ll> depth;
vector<vector<ll>> adj;
void dfspar(int u, int p) {
	if (p == -1) depth[u] = 0;
	else depth[u] = depth[p] + 1;
	for (int k = 0; k < LOG; ++k) {
		if (par[u][k] == -1) break;
		par[u][k+1] = par[par[u][k]][k];
	}
        for (auto v : adj[u]) {
                if(v == p) continue;
                par[v][0] = u;
                dfspar(v,u);
        }
}
ll kpar(ll x, ll k){
	for(ll j=0; j<LOG; j++){
		if(x == -1) break;
		if(k & (1<<j)) x = par[x][j];
	}
	return x;
}

ll lca(ll a, ll b){
    if (depth[a] < depth[b]) swap(a,b);
    a = kpar(a, depth[a] - depth[b]);
    if (a == b) return a; 
    for (ll k = LOG-1; k>=0; k--){
        if (par[a][k] != par[b][k]){
            a = par[a][k]; b = par[b][k];
        }
    }
    return par[a][0];
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    ll n, q; cin >> n >> q;
    ll e = n-1;
    adj.resize(n);
    depth.resize(n);
    depth[0] = 0;
    par.resize(n, vector<ll> (LOG+1));
    while (e--){
        ll u, v; cin >> u >> v;
        adj[u].emplace_back(v);
        adj[v].emplace_back(u);
    }
    dfspar(0, -1);
    while(q--){
        ll s, t, i; cin >> s >> t >> i;
        ll k = lca(s, t);
		ll dist = depth[s] + depth[t] - 2*depth[k];
		
		if (i > dist) cout << -1 << '\n';
		else {
			
			ll startdist = depth[s]-depth[k];
			if (i <= startdist) cout << kpar(s, i) << '\n';
			else {
				cout << kpar(t, dist-i) << '\n';
			}
			
		}
    }
}