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
const int maxn=1e6+5;

vector<pii> adj[maxn];
int v[maxn];
bool f=0;

void dfs(int x,int c){
	//debugp(x,c)
	if(v[x]==1-c){
		//debugp(v[x],c)
		f=1;
		return;
	}
	v[x]=c;
	for(auto [i,w]:adj[x]){
		if(v[i]==(c+w)%2)continue;
		dfs(i,(c+w)%2);
	}
}	

signed main(){
	ios_base::sync_with_stdio(0);cin.tie(0);
	int n,q;cin>>n>>q;
	memset(v,-1,sizeof(v));
	for(int i=0;i<q;i++){
		int x,y,b;cin>>x>>y>>b;
		adj[x-1].pb({y,b});
		adj[y].pb({x-1,b});
	}
	for(int i=0;i<=n;i++){
		if(v[i]==-1)dfs(i,0);
	}
	if(f){
		cout<<-1<<'\n';
		return 0;
	}
	for(int i=1;i<=n;i++){
		cout<<(((bool)v[i])^((bool)v[i-1]))<<' ';
	}
}
