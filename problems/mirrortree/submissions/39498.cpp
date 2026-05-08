#include <bits/stdc++.h>
using namespace std;

#ifdef DEBUG
#define dbg(...) printf(__VA_ARGS__);
#else
#define dbg(...)
#endif
#define sf scanf
#define pf printf
#define fi first
#define se second
#define pb emplace_back
#define sz(x) (int)x.size()
#define mnto(x,y) x=min(x,(__typeof__(x))y)
#define mxto(x,y) x=max(x,(__typeof__(x))y)
#define INF 1023456789
#define LINF 1023456789123456789
#define all(x) x.begin(), x.end()
typedef long long ll;
typedef long double ld;
typedef pair<int, int> ii;
typedef pair<ll, ll> pll;
typedef tuple<int, int, int> iii;
typedef tuple<int, int, int, int> iiii;
typedef vector<int> vi;
typedef vector<ii> vii;
typedef vector<pll> vll;
mt19937 rng(218);

#define maxn 100005
#define mod 1000000007

int n,m,dist[maxn],par[maxn],vis[maxn],deg[maxn],isleaf[maxn];
int idk=1009;
ll hh[maxn],ord[maxn];
vi AL[maxn],cycle,sinks,rem;
queue<int> q;
bool foundcycle;
set<ll> hashset;

void dfs(int u){
	vis[u]=true;
	for(int v:AL[u]){
		if(foundcycle)break;
		if(par[u]==v)continue;
		if(vis[v]){
			int x=u;
			while(x!=v){
				cycle.pb(x);
				x=par[x];
			}
			cycle.pb(v);
			foundcycle=true;
		}
		else{
			par[v]=u;
			dfs(v);
		}
	}
}

void die(){
	pf("NO\n");
	exit(0);
}

int main(){
	sf("%d%d",&n,&m);
	for(int i=0;i<m;++i){
		int a,b;
		sf("%d%d",&a,&b);
		AL[a].pb(b);
		AL[b].pb(a);
	}
	
	//check if its 1 big cycle
	bool bigcycle=true;
	for(int i=1;i<=n;++i){
		if(sz(AL[i])!=2)bigcycle=false;
	}
	if(bigcycle){
		if(n%2==1)pf("NO\n");
		else pf("YES\n");
		return 0;
	}
	
	//find one cycle
	dfs(1);
	
	//find a leaf
	memset(dist,-1,sizeof dist);
	for(int i:cycle){
		dist[i]=0;
		q.push(i);
	}
	int leaf=-1;
	while(!q.empty()){
		int u=q.front();q.pop();
		if(leaf!=-1)continue;
		for(int v:AL[u]){
			//visited, not parent and not in original cycle -> leaf
			if(dist[v]!=-1&&dist[v]!=dist[u]-1&&dist[v]!=0){
				leaf=v;
				break;
			}
			else if(dist[v]==-1){
				dist[v]=dist[u]+1;
				q.push(v);
			}
		}
	}
	
	//no leaf
	if(leaf==-1)die();
	
	//find all sinks
	//sink: cannot bfs further
	memset(dist,-1,sizeof dist);
	dist[leaf]=0;
	q.push(leaf);
	while(!q.empty()){
		int u=q.front();q.pop();
		bool sink=true;
		for(int v:AL[u]){
			if(dist[v]==-1){
				dist[v]=dist[u]+1;
				q.push(v);
				sink=false;
			}
			if(dist[v]-1==dist[u])sink=false;
		}
		if(sink)sinks.pb(u);
	}
	sinks.pb(leaf);
	
	//left n' be the number of nodes in the tree, l be the number of leaves
	//m=2(n'-1),n=2n'-l -> m+2=n+l=2n' -> l=m-n+2
	if(sz(sinks)!=m-n+2)die();
	
	//check if the trees match
	for(int i:sinks)rem.pb(i);
	for(int i=1;i<=n;++i){
		deg[i]=sz(AL[i]);
	}
	for(int i=0;i<=n;++i){
		ord[i]=rng();
	}
	for(int i:rem){
		isleaf[i]=1;
		hh[i]=rng()%mod;
		deg[i]=0;
		for(int j:AL[i]){
			if(isleaf[j])die();
		}
	}
	
	int cnt=0;
	while(!rem.empty()){
		++cnt;
		int u=rem.back();rem.pop_back();
		int numupd=0; //number of stuff that this updates
		for(int v:AL[u]){
			if(deg[v]==0)continue; //removed already
			++numupd;
			//hashing, from ry
			hh[v]*=idk;
			hh[v]+=hh[u];
			hh[v]%=mod;
			hh[v]*=ord[deg[v]];
			hh[v]+=hh[u];
			hh[v]%=mod;
			
			--deg[v];
			if(deg[v]<=1){
				rem.pb(v);
				deg[v]=0;
			}
		}
		
		//not a leaf, but updated 2, so die
		if(!isleaf[u]&&numupd>1)die();
		//leaf, but updated more than 2, so die
		if(numupd>2)die();
	}
	
	if(cnt!=n)die();
	
	//check if both sides match
	for(int i=1;i<=n;++i){
		if(!isleaf[i]){
			if(hashset.find(hh[i])==hashset.end())hashset.insert(hh[i]);
			else hashset.erase(hh[i]);
		}
	}
	
	if(sz(hashset)==0){
		pf("YES\n");
		return 0;
	}
	
	die();
}
