//Segment Tree is a State of Mind
#pragma GCC optimize("O2,unroll-loops")
#include <bits/stdc++.h>
using namespace std;
#define debug(x) cerr<<#x<<" is "<<x<<endl;
#define debugp(x,y) cerr<<#x<<' '<<#y<<" is "<<x<<' '<<y<<endl;
#define debugl(x) cerr<<#x<<" is ";for(auto p:x)cerr<<p<<" ";cerr<<endl;
#define debugpl(x) cerr<<#x<<" is ";for(auto p:x)cerr<<p.first<<" "<<p.second<<" , ";cerr<<endl;

#define int long long
typedef vector<int> vi;
typedef pair<int,int> pii;
typedef pair<int,pii> ipii;
#define pb push_back
#define fi first
#define se second
#define sz(x) (int)(x).size()
#define rdint(x,y) rnd()%(y-x+1)+x

const int inf=4e18+5;
const int mod=1e9+7;
const int mod2=998244353;
const int mod3=1e9+9;
const int maxn=2e5+5;

vector<pii> adj[maxn];
ipii e[maxn];
int d[maxn],dep[maxn],v[maxn];
int g[maxn],a[maxn],b[maxn],sd[maxn];
int ans[maxn];
int p[maxn][22];
int n;

void dfs(int x,int par){
	d[x]=d[par]+v[x];
	dep[x]=dep[par]+1;
	p[x][0]=par;
	for(auto [i,w]:adj[x]){
		if(i==par)continue;
		dfs(i,x);
	}
}

void dcmp(){
	for(int k=1;k<22;k++){
		for(int i=1;i<=n;i++)p[i][k]=p[p[i][k-1]][k-1];
	}
}

int kpar(int x,int k){
	for(int i=0;i<22;i++){
		if((1<<i)&k)x=p[x][i];
	}
	return x;
}

int lca(int x,int y){
	if(dep[x]>dep[y])swap(x,y);
	//debug(dep[y]-dep[x])
	y=kpar(y,dep[y]-dep[x]);
	//debug(y)
	if(x==y)return x;
	for(int k=21;k>=0;k--){
		if(p[x][k]!=p[y][k]){
			x=p[x][k];
			y=p[y][k];
		}
	}
	return p[x][0];
}

int gd(int x,int y){
	int l=lca(x,y);
	return d[x]+d[y]+v[l]-2*d[l];
}

int fs(int x){
	if(g[x]==x)return x;
	g[x]=fs(g[x]);
	return g[x];
}

void ms(int x,int y){
	if(fs(x)==fs(y))return;
	int px=fs(x),py=fs(y);
	int ep[]={a[px],b[px],a[py],b[py]};
	for(int i=0;i<4;i++){
		for(int j=i+1;j<4;j++){
			int cd=gd(ep[i],ep[j]);
			if(cd>sd[py]){
				sd[py]=cd;
				a[py]=ep[i];
				b[py]=ep[j];
			}
		}
	}
	g[px]=py;
}

signed main(){
	ios_base::sync_with_stdio(0);cin.tie(0);
	int q;cin>>n>>q;
	for(int i=1;i<n;i++){
		int x,y,w;cin>>x>>y>>w;
		adj[x].pb({y,w});
		adj[y].pb({x,w});
		e[i]={w,{x,y}};
	}
	for(int i=1;i<=n;i++)cin>>v[i];
	sort(e+1,e+n);
	for(int i=1;i<=n;i++){
		ans[0]=max(ans[0],v[i]);
		g[i]=i;
		a[i]=i;
		b[i]=i;
		sd[i]=v[i];
	}
	dfs(1,0);
	dcmp();
	//debug(gd(1,4))debug(lca(1,4))debug(p[4][0])
	for(int i=1;i<n;i++){
		ms(e[i].se.fi,e[i].se.se);
		ans[i]=max(ans[i-1],sd[fs(e[i].se.fi)]);
	}
	while(q--){
		int x;cin>>x;
		int in=(upper_bound(e,e+n,make_pair(x,make_pair(inf,inf)))-e)-1;
		cout<<ans[in]<<'\n';
	}
		
}
