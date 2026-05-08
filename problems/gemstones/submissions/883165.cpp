#include <bits/stdc++.h>
#pragma GCC optimize("O3", "Ofast")
// #define int long long
#define ll long long
#define se second
#define fi first
#define pb push_back
#define lf (id<<1)
#define rg ((id<<1)|1)
#define md ((l+r)>>1)
using namespace std;
typedef pair<int,int> pii;
typedef pair<pii,pii> ipii;
const int MAXN = 1e6+10;
const int MAXA = 5e4+10;
const int SQRT = 300;
const ll INF = 2e18;
const int MOD = 998244353;
const int LOG = 20;
ll sum(auto a, auto b){ 
	ll te = a+MOD+b; 
	for(; te >= MOD; ) te -= MOD;
	return te;
}
void chsum(auto &a, auto b){ a = sum(a,b); }
ll mul(auto a, auto b){ a%=MOD; b%=MOD; return 1ll*a*b%MOD; }
void chmul(auto &a, auto b){ a = mul(a,b); }
void chmn(auto &a, auto b){ a = min(a, b); }
void chmx(auto &a, auto b){ a = max(a, b); }

ll expo(int a, int b){
	if(b==0) return 1;
	ll te = expo(a, b/2); te = mul(te,te); // temporary -> te
	return (b%2 ? mul(te, a) : te);
}
vector <int> dx = {0, 0, -1, 1};
vector<int> dy = {-1, 1, 0, 0};

int n, a[MAXN], dep[MAXN], node[MAXN], q, val[MAXN];
vector<int> adj[MAXN];
unordered_map<int,int> ma[MAXN];
int anc[MAXN][LOG+5], par[MAXN], in[MAXN], out[MAXN], num;

void dfs(int nw, int pa){
	num++;
	in[nw] = num;
	anc[nw][0] = pa;
	dep[nw] = dep[pa]+1;
	for(auto nx : adj[nw]){
		dfs(nx, nw);
	}
	out[nw] = num;
}
int LCA(int x, int y){
	if(in[y] <= in[x] && in[x] <= out[y]) return y;
	if(in[x] <= in[y] && in[y] <= out[x]) return x;

	for(int j=LOG-1; j>=0; j--){
		int te = anc[y][j];
		if(!(in[te] <= in[x] && in[x] <= out[te])) y = anc[y][j];
	}
	return anc[y][0];
}
signed main(){ 
	ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>n>>q;
	int nw = 1; val[1] = 0; node[0] = 1;

	in[0] = 0;
	int cnt = 1;
	for(int i=1; i<=n; i++){
		cin>>a[i];
		if(val[nw] == a[i]){
			nw = par[nw];
		} else {
			// add child
			if(ma[nw][a[i]] == 0){
				//baru
				++cnt;
				adj[nw].pb(cnt); par[cnt] = nw;
				// cout << nw << ' '<< cnt << ' '<< a[i] << ' '<< i<< " i\n";
				ma[nw][a[i]] = cnt; val[cnt] = a[i];
			} 
			nw = ma[nw][a[i]];
		}
		node[i] = nw;
		// cout <<i <<' '<< nw << " nw\n";
	}
	out[0] = cnt;
	dfs(1, 0);
	for(int j=1; j<LOG; j++)
		for(int i=1; i<=cnt; i++)
			anc[i][j] = anc[anc[i][j-1]][j-1];

	while(q--){
		int u,v; cin>>u>>v; u = node[u-1]; v = node[v];
		int lca = LCA(u, v);
		// cout << u << ' '<< v << ' '<< lca << " lca\n";
		cout << dep[u]+dep[v]-2*dep[lca] << '\n';
	}
} 