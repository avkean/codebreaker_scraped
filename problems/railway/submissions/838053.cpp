#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll,ll>;
using vll = vector<ll>;
#define REP(i,a,n) for (long long i = (a); i <= (n); i++)
#define REVREP(i,n,a) for (long long i = (n); i >= (a); i--)
#define MASK(i) (1LL << (i)) // returns 2^i
#define INF LLONG_MAX/4
#define LOG 17LL
vector<vll> par;
vector<ll> depth;
vector<ll> dist;
vector<vector<pll>> adj;
void dfsd(ll u){
	for (auto [v, w] : adj[u]) {
		if (v != par[u][0]){
			par[v][0] = u;
			depth[v] = depth[u] + 1;
                        dist[v] = dist[u] + w;
			dfsd(v);
		}
	}
}
void dfspar(int u, int p) {
	for (int k = 0; k < LOG; ++k) {
		if (par[u][k] == -1) break;
		par[u][k+1] = par[par[u][k]][k];
	}
        for (auto [v,w] : adj[u]) {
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
    ll n, e, q; cin >> n >> q; e = n-1;
    adj.resize(n+1);
    depth.resize(n+1);
    depth[1] = 0;
    dist.resize(n+1);
    dist[1] = 0;
    par.resize(n+1, vector<ll> (LOG+1));
    while(e--){
        ll u, v, w; cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    dfsd(1);
    dfspar(1, -1);
    while(q--){
        ll x, y; cin >> x >> y;
        ll lcaxy = lca(x, y);
        cout << dist[x] + dist[y] - 2*dist[lcaxy] << '\n';
    }

}