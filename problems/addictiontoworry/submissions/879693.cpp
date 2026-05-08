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
int d[maxn];

void dfs(int x,int p){
	for(auto [i,w]:adj[x]){
		if(i==p)continue;
		d[i]=d[x]+w;
		dfs(i,x);
	}
}

signed main(){
	ios_base::sync_with_stdio(0);cin.tie(0);
	int n;cin>>n;
	for(int i=1;i<n;i++){
		int x,y,w;cin>>x>>y>>w;
		adj[x].pb({y,w});
		adj[y].pb({x,w});
	}
	int q,k;cin>>q>>k;
	dfs(k,0);
	while(q--){
		int x,y;cin>>x>>y;
		cout<<d[x]+d[y]<<'\n';
	}
}
