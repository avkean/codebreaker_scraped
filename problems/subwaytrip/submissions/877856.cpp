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

signed main(){
	ios_base::sync_with_stdio(0);cin.tie(0);
	int n,m;cin>>n>>m;
	map<int,map<int,vector<ipii>>> adj;//station, company
	for(int i=0;i<m;i++){
		int x,y,c;cin>>x>>y>>c;
		adj[x][c].pb({0,{y,c}});
		adj[y][c].pb({0,{x,c}});
		adj[x][0].pb({1,{x,c}});
		adj[x][c].pb({0,{x,0}});
		adj[y][0].pb({1,{y,c}});
		adj[y][c].pb({0,{y,0}});
	}
	priority_queue<ipii,vector<ipii>,greater<ipii>> pq;
	pq.push({0,{1,0}});
	map<int,map<int,bool>> v;
	while(sz(pq)){
		auto [cd,cxc]=pq.top();
		auto [x,c]=cxc;
		pq.pop();
		if(v[x][c])continue;
		v[x][c]=1;
		if(x==n){
			cout<<cd<<'\n';
			return 0;
		}
		for(auto [w,inc]:adj[x][c]){
			auto [i,nc]=inc;
			if(v[i][nc])continue;
			pq.push({w+cd,inc});
		}
	}
	cout<<-1<<'\n';
}
