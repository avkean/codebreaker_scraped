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
const int maxn=3e6+5;

int s[maxn],d[maxn];
vector<pii> m[maxn];
vi adj[maxn];
int n,k,p,np;
int ans=0,bans=0;

void mm(int x,int y,int cd){
	if(sz(m[x])>sz(m[y]))swap(m[x],m[y]);//y is bigger
	int par=sz(m[y])-sz(m[x]);//m[x][i]=m[y][i+par];
	for(int i=0;i<sz(m[x]);i++){
		int td=k-m[x][i].fi+2*cd;
		if(m[y][0].fi<td)continue;
		int j=m[y][0].fi-td;
		if(j>=sz(m[y]))continue;
		bans+=(m[x][i].se*m[y][j].se)*(p-k);
		//debug(bans)
	}
	for(int i=0;i<sz(m[x]);i++){
		assert(m[y][i+par].fi==m[x][i].fi);
		m[y][i+par].se+=m[x][i].se;
	}	
}

void dfs(int x,int p){
	d[x]=d[p]+1;
	if(d[x]>k){
		bans+=np-k;
		//debug(bans)
	}
	s[x]=1;
	for(auto i:adj[x]){
		if(i==p)continue;
		dfs(i,x);
		s[x]+=s[i];
		mm(i,x,d[x]);
	}
	m[x].pb({d[x],1});
	//debug(x)debugpl(m[x])
	ans+=s[x]*(n-s[x]);
}

long long find_cost(signed N, signed P, signed K, signed A[], signed B[]){
	n=N,p=P,k=K,np=p;
	for(int i=0;i<n-1;i++){
		adj[A[i]].pb(B[i]);
		adj[B[i]].pb(A[i]);
	}
	dfs(1,0);
	//debugp(ans,bans)
	return ans+bans;
}
