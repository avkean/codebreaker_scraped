#include "race.h"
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

int n,k;
vector<pii> adj[maxn];
map<int,int> m[maxn]; //dist, mindepth
int d[maxn],dis[maxn];
int ans=inf;

void ms(int x,int y){
	if(sz(m[x])>sz(m[y]))swap(m[x],m[y]);//y bigger
	for(auto [cd,md]:m[x]){
		int td=2*dis[y]-cd+k;
		if(m[y].find(td)==m[y].end())continue;
		ans=min(ans,m[y][td]+md-2*d[y]);
	}
	for(auto [cd,md]:m[x]){
		if(m[y].find(cd)!=m[y].end()){
			m[y][cd]=min(md,m[y][cd]);
		}else m[y][cd]=md;
	}
}

void dfs(int x,int p){
	d[x]=d[p]+1;
	m[x][dis[x]]=d[x];
	//debug(x)debugp(d[x],dis[x])
	for(auto [i,w]:adj[x]){
		if(i==p)continue;
		dis[i]=dis[x]+w;
		dfs(i,x);
		ms(i,x);
	}
	//debugpl(m[x])
}

signed best_path(signed N, signed K, signed H[][2], signed L[]){
	n=N,k=K;
	for(int i=0;i<n-1;i++){
		adj[H[i][0]].pb({(int)H[i][1],(int)L[i]});
		adj[H[i][1]].pb({(int)H[i][0],(int)L[i]});
	}
	dfs(0,n);
	if(ans==inf)return -1;
	return (int)ans;
}

