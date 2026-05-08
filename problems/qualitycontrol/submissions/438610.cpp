#include <bits/stdc++.h>
using namespace std;
#define int long long
int n;
vector<pair<int,long long> > adj[100005],aux[100005];
int num[100005],pre[100005],pos[100005],dep[100005];
long long dist[100005];
vector<int> eul;
pair<int,int> sparse[20][200005];
void dfs(int x, int p){
	pre[x]=eul.size();
	eul.push_back(x);
	for(auto i:adj[x]) if(i.first!=p){
		dep[i.first]=dep[x]+1;
		dist[i.first]=dist[x]+i.second;
		dfs(i.first,x);
		eul.push_back(x);
	}
	pos[x]=eul.size()-1;
}
void build(){
	int sz=eul.size();
	for(int i=0; i<sz; i++) sparse[0][i]={dep[eul[i]],eul[i]};
	for(int i=1; i<20; i++){
		for(int j=0; j<=sz-(1<<i); j++){
			sparse[i][j]=min(sparse[i-1][j],sparse[i-1][j+(1<<(i-1))]);
		}
	}
}
int lca(int a, int b){
	if(pre[a]>pos[b]) swap(a,b);
	int x=pre[a],y=pos[b],len=y-x+1;
	int l=31-__builtin_clz(len);
	return min(sparse[l][x],sparse[l][y-(1<<l)+1]).second;
}
bool cmp(int a, int b){return pre[a]<pre[b];}
long long subt[100005],sum;
pair<long long,int> best;
int rt;
void ddfs(int x, long long d){
	sum+=d*num[x];
	subt[x]=num[x];
	for(auto i:aux[x]){
		ddfs(i.first,d+i.second);
		subt[x]+=subt[i.first];
	}
}
void rer(int x){
	if(num[x]!=0) best=min(best,make_pair(sum,x));
	long long os=sum;
	for(auto i:aux[x]){
		sum-=i.second*subt[i.first];
		sum+=i.second*(subt[rt]-subt[i.first]);
		rer(i.first);
		sum=os;
	}
}
int32_t main(){
    ios::sync_with_stdio(0);cin.tie(0);
    cin >> n;
    for(int i=0; i<n-1; i++){
		int a,b;
		long long c;
		cin >> a >> b >> c;
		adj[a].push_back({b,c});
		adj[b].push_back({a,c});
	}
	dfs(1,-1);
	build();
	int m;
	cin >> m;
	vector<int> inp,undo;
	while(m--){
		int f;
		cin >> f;
		for(int i=0; i<f; i++){
			int x;
			cin >> x;
			inp.push_back(x);
			undo.push_back(x);
			num[x]++;
		}
		sort(inp.begin(),inp.end(),cmp);
		stack<int> stuff;
		stuff.push(inp[0]);
		for(int i=1; i<(int)inp.size(); i++){
			if(inp[i]==inp[i-1]) continue;
			int x=inp[i],y=stuff.top(),prev=-1;
			if(pre[x]>pre[y]&&pos[x]<pos[y]){
				stuff.push(x);
				continue;
			}
			while(!stuff.empty()&&pre[x]>pos[stuff.top()]){
				if(prev!=-1) aux[stuff.top()].push_back({prev,dist[prev]-dist[stuff.top()]});
				prev=stuff.top();
				stuff.pop();
			}
			int z=lca(prev,x);
			if(stuff.empty()||z!=stuff.top()) stuff.push(z),undo.push_back(z);
			aux[stuff.top()].push_back({prev,dist[prev]-dist[stuff.top()]});
			stuff.push(x);
		}
		int prev=-1;
		while(!stuff.empty()){
			if(prev!=-1) aux[stuff.top()].push_back({prev,dist[prev]-dist[stuff.top()]});
			prev=stuff.top();
			stuff.pop();
		}/*
		for(int i=1; i<=n; i++){
			cout << i << ":\n";
			for(auto j:aux[i]) cout << j.first << ' ' << j.second << '\n';
			cout << '\n';
		}
		*/
		rt=prev;
		ddfs(rt,0);
		best={1e16,-1};
		rer(rt);
		cout << best.second << '\n';
		for(int i:undo){
			num[i]=0;
			aux[i].clear();
			subt[i]=0;
		}
		inp.clear();
		undo.clear();
		sum=0;
	}
}
/*6
1 2 20
2 3 10
3 4 10
5 1 20
6 1 10
3
4 5 6 6 3*/
