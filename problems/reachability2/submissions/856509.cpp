#include <bits/stdc++.h>
#define pii pair<int,int>
#define ll long long
using namespace std;

const int MAX=5005;

int N;
int A[MAX];
vector<int> adj[MAX];
int sz[MAX];
bool vis[MAX];

bool ans=1;

void dfs0(int x,int p){
	sz[x]=1;
	for (auto y:adj[x]) if (y!=p) dfs0(y,x),sz[x]+=sz[y];
}

vector<bool> dfs1(int x,int p,int t){
	if (A[x]!=t){
		vector<bool> vct(sz[x]+1,0);
		vct[0]=1;
		if (A[x]>t) return vct;
		if (A[x]<vct.size()) vct[A[x]]=1;
		return vct;
	}
	vis[x]=1;
	vector<bool> vctx={0,1};
	int sx=1;
	for (auto y:adj[x]){
		if (y==p) continue;
		auto vcty=dfs1(y,x,t);
		int sy=vcty.size()-1;
		vector<bool> nxt(sx+sy+1,0);
		for (int i=0;i<=sx;i++) for (int j=0;j<=sy;j++) if (vctx[i]&&vcty[j]) nxt[i+j]=1;
		vctx=nxt;
		sx+=sy;
	}
	if (A[x]<vctx.size()&&vctx[A[x]]) vctx[0]=1;
	return vctx;
}

int main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>N;
	for (int i=0;i<N;i++) cin>>A[i];
	for (int i=0;i<N-1;i++){
		int a,b;cin>>a>>b;a--,b--;
		adj[a].push_back(b),adj[b].push_back(a);
	}
	for (int i=0;i<N;i++) if (!vis[i]){
		dfs0(i,-1);
		if (!dfs1(i,-1,A[i])[0]) ans=0;
	}
	cout<<(ans?"YES":"NO")<<'\n';
}
