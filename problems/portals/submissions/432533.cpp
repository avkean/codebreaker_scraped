#include <bits/stdc++.h>
using namespace std;

#define int long long 
#define ld long double
#define show(x,y) cout << y << " " << #x << endl;
#define show2(x,y,i,j) cout << y << " " << #x << "  " << j << " " << #i << endl;
#define show3(x,y,i,j,p,q) cout << y << " " << #x << "  " << j << " " << #i << "  " << q << " " << #p << endl;
#define show4(x,y) for(auto it:y) cout << it << " "; cout << #x << endl;
typedef pair<int,int>pii;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
typedef pair<int,char>pi2;

vector<int>adj[300005];
int visited[300005];
int color[300005];

void dfs(int index, int k){
	visited[index]=true;
	color[index]=k;
	for(auto it:adj[index]){
		if(!visited[it]){
			dfs(it,k);
		}
	}
}

struct DSU{
	vector<int>e;
	void init(int n){
		e=vector<int>(n,-1);
	}
	
	int get(int x){return e[x]<0?x:e[x]=get(e[x]);}
	
	bool sameSet(int x, int y){
		return get(x)==get(y);
	}
	
	bool unite(int x, int y){
		x=get(x); y=get(y);
		if(x==y) return 0;
		if(e[x]>e[y]) swap(x,y);
		e[x]+=e[y];
		e[y]=x;
		return 1;
	}
};

void solve(){
	int n;
	cin >> n;
	pair<pii,pii>arr[n+5];
	int cost[n+5];
	int a,b,c,d;
	for(int x=0;x<n;x++){
		cin >> cost[x];
		cin >> a >> b >> c >> d;
		arr[x]={{a,b},{c,d}};
		adj[a].push_back(b);
		adj[b].push_back(a);
		adj[c].push_back(d);
		adj[d].push_back(c);
	}
	
	int ptr=1;
	for(int x=1;x<=2*n;x++){
		if(visited[x]) continue;
		dfs(x,ptr);
		ptr++;
	}
	
	DSU dsu;
	dsu.init(2*n+5);
	
	pair<int,pii>edge[n];
	for(int x=0;x<n;x++){
		int a=color[arr[x].first.first];
		int b=color[arr[x].second.second];
		edge[x]={cost[x],{a,b}};
	}
	sort(edge,edge+n);
	
	int counter=0;
	for(int x=0;x<n;x++){
		int a=edge[x].second.first;
		int b=edge[x].second.second;
		int w=edge[x].first;
		if(dsu.sameSet(a,b)) continue;
		dsu.unite(a,b);
		counter+=w;
	}
	
	cout << counter;	
}	

int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t=1;
	//cin >> t;
	while(t--){
		solve();
	}
}
