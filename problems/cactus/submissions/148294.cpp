#include <bits/stdc++.h>
using namespace std;

#ifdef DEBUG
#define dbg(...) printf(__VA_ARGS__);
#define getchar_unlocked getchar
#else
#define dbg(...)
#endif
#define sf scanf
#define pf printf
#define fi first
#define se second
#define pb push_back
#define psf push_front
#define ppb pop_back
#define ppf pop_front
#define sz(x) (int)x.size()
#define mnto(x,y) x=min(x,(__typeof__(x))y)
#define mxto(x,y) x=max(x,(__typeof__(x))y)
#define INF 1023456789
#define LINF 1023456789123456789
#define all(x) x.begin(),x.end()
#define lb(x,v) (lower_bound(all(x),v)-x.begin())
#define ub(x,v) (upper_bound(all(x),v)-x.begin())
#define disc(x) sort(all(x));x.resize(unique(all(x))-x.begin());
typedef long long ll;
typedef long double ld;
typedef pair<int,int> ii;
typedef pair<ll,ll> pll;
typedef tuple<int,int,int> iii;
typedef tuple<int,int,int,int> iiii;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef vector<ii> vii;
mt19937 rng(time(0));

#define mod 998244353
#define maxn 500005
#define maxm 1000005

inline int add(int a,int b){
	int r=a+b;
	while(r>=mod)r-=mod;
	while(r<0)r+=mod;
	return r;
}

inline int mult(int a,int b){
	return (int)(((ll)(a*b))%mod);
}

inline int rd(){
	int x=0;
	char ch=getchar_unlocked();
	while(!(ch&16))ch=getchar();//keep reading while current character is whitespace
    while(ch&16){//this will break when ‘\n’ or ‘ ‘ is encountered
		x=(x<<3)+(x<<1)+(ch&15);
		ch=getchar_unlocked();
	}
	return x;
}

int n,m,u[maxn],v[maxn],num[maxn],low[maxn],cnt,dep[maxn],par[maxn],pedge[maxn];
int vis[maxn];
ll ways[maxn];
vii AL[maxn];
bool bridge[maxm],back[maxm],mark[maxm];

void dfs(int u,int p){
	num[u]=low[u]=cnt++;
	for(auto[v,i]:AL[u]){
		if(num[v]==-1){
			par[v]=u;
			pedge[v]=i;
			dep[v]=dep[u]+1;
			dfs(v,u);
			low[u]=min(low[u],low[v]);
			if(low[v]>num[u]){
				bridge[i]=true;
			}
		}
		else if(v!=p){
			back[i]=true;
			low[u]=min(low[u],num[v]);
		}
	}
}

ll dfs2(int u,int p){
	vis[u]=true;
	ll res=1;
	for(auto[v,i]:AL[u]){
		if(v==p)continue;
		res=(res*dfs2(v,u))%mod;
	}
	int nc=AL[u].size()-(p!=-1);
	if(p!=-1)res=(ways[nc+1]*res)%mod;
	else res=(ways[nc]*res)%mod;
	return res;
}

void solve(){
	sf("%d%d",&n,&m);
	for(int i=1;i<=n;++i){
		AL[i].clear();
		num[i]=-1;
		low[i]=0;
		vis[i]=false;
	}
	for(int i=0;i<m;++i){
		sf("%d%d",&u[i],&v[i]);
		AL[u[i]].pb({v[i],i});
		AL[v[i]].pb({u[i],i});
		bridge[i]=false;
		mark[i]=false;
		back[i]=false;
	}
	cnt=0;
	dep[1]=0;
	dfs(1,-1);
	bool cactus=true;
	for(int i=0;i<m;++i){
		if(!back[i])continue;
		int x=u[i],y=v[i];
		if(dep[x]>dep[y])swap(x,y);
		while(y!=x){
			if(mark[pedge[y]]){
				pf("0\n");
				return;
			}
			mark[pedge[y]]=true;
			y=par[y];
		}
	}
	for(int i=1;i<=n;++i)AL[i].clear();
	for(int i=0;i<m;++i){
		if(!bridge[i])continue;
		AL[u[i]].pb({v[i],i});
		AL[v[i]].pb({u[i],i});
	}
	ll ans=1;
	for(int i=1;i<=n;++i){
		if(!vis[i])ans=(ans*dfs2(i,-1))%mod;
	}
	pf("%lld\n",ans);
}

int main(){
	ways[0]=ways[1]=1;
	for(int i=2;i<maxn;++i){
		ways[i]=ways[i-1]+(i-1)*ways[i-2];
		ways[i]%=mod;
	}
	int t;sf("%d",&t);
	while(t--)solve();
}

/*
92
10 10
8 4
8 7
8 5
8 6
1 9
6 10
5 2
4 1
6 3
8 2

10 11
4 6
2 3
7 10
9 7
4 2
2 5
2 1
1 5
7 3
2 9
2 8

10 12
7 1
7 2
7 9
9 4
7 4
4 3
5 10
3 8
5 3
10 7
1 5
8 6
*/
