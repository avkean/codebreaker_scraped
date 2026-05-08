#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 2e5+5;

vector<ll> adj[maxn];

ll N;
ll depth[maxn],d1[maxn],d2[maxn];

void dfs(ll x,ll p){
	d1[x] = d2[x] = x;

	for(ll child:adj[x]) if(child!=p){
		depth[child] = depth[x]+1;
		dfs(child,x);
		d1[x] = (depth[d1[x]]<depth[d1[child]] ? d1[child]:d1[x]);
	}
	for(ll child:adj[x]) if(child!=p && d1[child]!=d1[x]){
		d2[x] = (depth[d2[x]]<depth[d1[child]] ? d1[child]:d2[x]);
	}
}

ll f[maxn];

int main(){
	scanf("%lld",&N);
	for(int i=1;i<N;i++){
		ll u,v;scanf("%lld%lld",&u,&v);
		adj[u].push_back(v);
		adj[v].push_back(u);
	}

	depth[1] = 0;
	dfs(1,-1);

	for(int i=1;i<=N;i++){
		//cerr << d1[i] << ' ' << d2[i] << '\n';
		f[depth[d2[i]]-1] = max(f[depth[d2[i]]-1],depth[d1[i]]+depth[d2[i]]-2*depth[i]);
	}

	for(int i=N-2;i>=0;i--) f[i] = max(f[i],f[i+1]);

	ll D = *max_element(depth+1,depth+N+1);
	ll ans = 0;
	for(int x=1;x<=N;x++){
		while(ans<D && ((f[ans]+1)/2)+x > ans){
			ans++;
		}
		printf("%lld ",ans);
	}
}