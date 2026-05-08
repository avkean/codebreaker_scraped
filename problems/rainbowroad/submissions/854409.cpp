#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
using namespace std;

const int MAX=1e5+5;

vector<pii> adj[MAX];

int N;

ll ans=0;

int sz[MAX];
bool vis[MAX];

void dfs(int x,int p){
	sz[x]=1;
	for (auto [y,_]:adj[x]) if (y!=p&&!vis[y]) dfs(y,x),sz[x]+=sz[y];
}

int ctr(int x,int p,int t){
	for (auto [y,_]:adj[x]) if (y!=p&&!vis[y]&&sz[y]*2>t) return ctr(y,x,t);
	return x;
}

int C[128];
int D[128];

void dfs0(int x,int p,int c){
	C[c]++;
	for (auto [y,j]:adj[x]) if (y!=p&&!vis[y]) dfs0(y,x,c|(1<<j));
}

ll calc(int x,int p,int c){
	fill_n(C,128,0);
	dfs0(x,p,c);
	copy(C,C+128,D);
	for (int k=0;k<7;k++) for (int i=0;i<128;i++){
		if (!(i&(1<<k))) C[i]+=C[i|(1<<k)];
	}
	ll val=0;
	for (int i=0;i<128;i++) val+=C[i]*(ll)D[127-i];
	return val;
}

void cd(int x,int p){
	dfs(x,p);
	int c=ctr(x,p,sz[x]);
	
	for (auto [y,w]:adj[c]) if (!vis[y]) ans-=calc(y,c,1<<w);
	ans+=calc(c,-1,0);
	vis[c]=1;
	for (auto [y,_]:adj[c]) if (!vis[y]) cd(y,c);
}

int main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>N;
	for (int i=0;i<N-1;i++){
		int a,b,c;cin>>a>>b>>c;a--,b--,c--;
		adj[a].push_back({b,c});
		adj[b].push_back({a,c});
	}
	cd(0,-1);
	cout<<ans<<'\n';
}
