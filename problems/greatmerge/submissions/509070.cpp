#include <bits/stdc++.h>
using namespace std;

#define int long long 
#define ld long double
#define show(x,y) cout << y << " " << #x << endl;
#define show2(x,y,i,j) cout << y << " " << #x << "  " << j << " " << #i << endl;
#define show3(x,y,i,j,p,q) cout << y << " " << #x << "  " << j << " " << #i << "  " << q << " " << #p << endl;
#define show4(x,y) for(auto it:y) cout << it << " "; cout << #x << endl;
typedef pair<int,int>pii;
typedef array<int,4>pi2;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());

int n,q;
vector<int>adj[100005];
int in[100005];
int out[100005];
int ptr=0;

void dfs(int index, int par){
	in[index]=++ptr;
	for(auto it:adj[index]){
		if(it==par) continue;
		dfs(it,index);
	}
	out[index]=ptr;
}

struct DSU{
	vector<int>e;
	void init(int n){
		e=vector<int>(n,-1);
	}
	
	int get(int x){
		return e[x]<0?x:e[x]=get(e[x]);
	}
	
	bool unite(int x, int y){
		x=get(x); y=get(y);
		if(x==y) return false;
		if(in[x]>in[y]) swap(x,y);
		e[x]+=e[y];
		e[y]=x;
		return true;
	}
};

int fw[100005];

void upd(int x, int y){
	while(x<100005){
		fw[x]+=y;
		x+=x&(-x);
	}
}

int sum(int x){
	int counter=0;
	while(x>0){
		counter+=fw[x];
		x-=x&(-x);
	}
	return counter;
}

int query(int x, int y){	
	if(x>y) return 0;
	return sum(y)-sum(x-1);	
}

void solve(){
	cin >> n >> q;
	pair<char,pii>que[q];
	for(int x=0;x<q;x++){
		cin >> que[x].first >> que[x].second.first >> que[x].second.second;
		if(que[x].first=='A'){
			int a=que[x].second.first;
			int b=que[x].second.second;
			adj[a].push_back(b);
			adj[b].push_back(a);
		}
	}
	
	for(int x=1;x<=n;x++){
		if(in[x]==0){
			dfs(x,-1);
		}
	}
	
	DSU dsu;
	dsu.init(n+5);
	
	for(int x=0;x<q;x++){
		int a=que[x].second.first;
		int b=que[x].second.second;
		if(que[x].first=='A'){
			//add
			if(in[a]<in[b]) swap(a,b);
			//a is the deeper node
			//unhide a
			int hold=query(in[a]+1,out[a]);
			upd(in[a],hold+1);
			
			//hide b
			b=dsu.get(b); 
			upd(in[b],-hold-1);
			
			//merge
			dsu.unite(a,b);
		}
		else{
			//query
			if(in[a]<in[b]) swap(a,b);
			int hold=1+query(in[a]+1,out[a]);
			int sz=-dsu.e[dsu.get(a)];
			cout << hold*(sz-hold) << "\n";
		}
	}
}

int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t=1;
	//cin >> t;
	//freopen("in.txt","r",stdin);
	while(t--){
		solve();
	}
}
