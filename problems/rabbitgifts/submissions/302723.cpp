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
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

#define mod 1000000007

inline int rd(){
	int x=0;
	char ch=getchar_unlocked();
	while(!(ch&16))ch=getchar_unlocked();//keep reading while current character is whitespace
    while(ch&16){//this will break when ‘\n’ or ‘ ‘ is encountered
		x=(x<<3)+(x<<1)+(ch&15);
		ch=getchar_unlocked();
	}
	return x;
}

#define maxn 200005

struct fenwick{
	int n;
	vector<int> ft;
	void init(int _n){
		n=_n;
		ft.resize(n+1,0);
	}
	void up(int x,int v){
		while(x<=n)ft[x]+=v,x+=x&-x;
	}
	int qry(int x){
		x=min(x,n);
		int res=0;
		while(x)res+=ft[x],x-=x&-x;
		return res;
	}
}fw[maxn];

int n,q,a[maxn],p[maxn];
vi primes[maxn];
set<ii> s[maxn];

void add(int p,int v,int i){
	auto it=s[p].lower_bound({v,0});
	if(it==s[p].end()){
		fw[p].up(i/p,1);
	}
	else if((*it).fi!=v){
		fw[p].up(i/p,1);
	}
	else if((*it).se>i){
		fw[p].up((*it).se/p,-1);
		fw[p].up(i/p,1);
	}
	s[p].insert({v,i});
}

void rem(int p,int v,int i){
	auto it=s[p].lower_bound({v,i});
	if(it==s[p].begin()||(*prev(it)).fi!=v){
		fw[p].up(i/p,-1);
		if(it!=--s[p].end()&&(*next(it)).fi==v){
			fw[p].up((*next(it)).se/p,1);
		}
	}
	s[p].erase(it);
}

int main(){
	sf("%d%d",&n,&q);
	for(int i=1;i<=n;++i)sf("%d",&a[i]);
	memset(p,-1,sizeof p);
	for(int i=2;i<=n;++i){
		if(p[i]!=-1)continue;
		p[i]=i;
		fw[i].init(n/i+1);
		if(i>n/i)continue;
		for(int k=i*i;k<=n;k+=i){
			p[k]=i;
		}
	}
	for(int i=2;i<=n;++i){
		int cur=i;
		while(cur!=1){
			int x=p[cur];
			primes[i].pb(x);
			while(cur%x==0)cur/=x;
		}
		for(int p:primes[i]){
			add(p,a[i],i);
		}
	}
	for(int i=0;i<q;++i){
		int s,t,x,l;
		sf("%d%d%d%d",&s,&t,&x,&l);
		for(int p:primes[s]){
			rem(p,a[s],s);
			add(p,t,s);
		}
		a[s]=t;
		int ans=0;
		for(int p:primes[x]){
			ans=max(ans,fw[p].qry(l));
		}
		pf("%d\n",ans);
	}
}

/*
6 2
1 2 3 4 5 6
4 2 6 2
3 6 6 2

2
1

9 4
1 2 1 2 1 1 1 2 2
6 3 8 4
8 1 6 3
5 2 5 5
2 10 6 10

2
3
1
4
*/
