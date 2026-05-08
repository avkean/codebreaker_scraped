#include <bits/stdc++.h>
#define pii pair<int,int>
#define ll long long
using namespace std;

const int MAX=305;
const ll INF=1LL<<60;

int N,M,Q;
ll adj[MAX][MAX];
ll dst[MAX][MAX];
bool X[MAX];
bool vis[MAX];
vector<int> ord;
vector<pii> qs[MAX];
vector<ll> ans[MAX];

int main(){
	ios::sync_with_stdio(0);cin.tie(0);
	int s,d,b;
	cin>>N>>M>>s>>d>>b;Q=d+b;s--;
	for (int x=0;x<N;x++) for (int y=0;y<N;y++) adj[x][y]=INF;
	for (int x=0;x<N;x++) for (int y=0;y<N;y++) dst[x][y]=(x==y?0:INF);
	for (int i=0;i<M;i++){
		int a,b;ll w;cin>>a>>b>>w;a--,b--;
		adj[a][b]=adj[b][a]=min(adj[a][b],w);
	}
	int ci=0;
	for (int i=0;i<Q;i++){
		char c;cin>>c;
		if (c=='b'){
			int a;cin>>a;a--;
			qs[ci].push_back({s,a});
			s=a;
		}else{
			int a;cin>>a;a--;
			ord.push_back(a);
			X[a]=1;
			ci++;
		}
	}
	for (int i=0;i<N;i++) if (!X[i]) ord.push_back(i);
	fill_n(X,N,0);
	for (int i=N-1;i>=0;i--){
		int a=ord[i];
		X[a]=1;
		fill_n(vis,N,0);
		dst[a][a]=0;
		while (true){
			int x=-1;ll m=INF;
			for (int i=0;i<N;i++) if (X[i]&&!vis[i]&&dst[a][i]<m) x=i,m=dst[a][i];
			if (x==-1) break;
			vis[x]=1;
			for (int y=0;y<N;y++) dst[a][y]=min(dst[a][y],adj[x][y]+dst[a][x]);
		}
		for (int x=0;x<N;x++) for (int y=0;y<N;y++) dst[x][y]=min(dst[x][y],dst[y][x]);
		for (int x=0;x<N;x++) for (int y=0;y<N;y++) dst[x][y]=min(dst[x][y],dst[a][x]+dst[a][y]);
		for (auto [x,y]:qs[i]) ans[i].push_back(dst[x][y]>=INF?-1:dst[x][y]);
	}
	for (auto vct:ans) for (auto a:vct) cout<<a<<'\n';
}
