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
#define sz(x) (int)x.size()
#define mnto(x,y) x=min(x,(__typeof__(x))y)
#define mxto(x,y) x=max(x,(__typeof__(x))y)
#define INF 1023456789
#define LINF 1023456789123456789
#define all(x) x.begin(), x.end()
#define disc(x) sort(all(x));x.resize(unique(all(x))-x.begin());
typedef long long ll;
typedef long double ld;
typedef pair<int, int> ii;
typedef pair<ll, ll> pll;
typedef tuple<int, int, int> iii;
typedef tuple<int, int, int, int> iiii;
typedef vector<int> vi;
typedef vector<ii> vii;
typedef vector<pll> vll;
mt19937 rng(time(0));

#define mod 1000000007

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

#define maxn 1000005

int n,m,u[maxn];
ll w[maxn];
vector<int> stuff[maxn];

bool cmp(int a,int b){
	if(a<=m&&b>m)return true;
	else if(a>m&&b<=m)return false;
	else if(a<=m&&b<=m)return w[a]>w[b];
	else return w[a]<w[b];
}

bool cmp2(int a,int b){
	if(a<=m&&b>m)return true;
	else if(a>m&&b<=m)return false;
	else if(a<=m&&b<=m)return w[a]<w[b];
	else return w[a]>w[b];
}

vector<int> solve(){
	//pf("solve:\n");
	vector<pair<ll,ll>> ranges;
	for(int i=1;i<=n;++i){
		if(i<=m)ranges.pb({w[i],w[i]});
		else{
			if(w[u[i]]<=w[i])ranges.pb({w[i],w[i]});
			else ranges.pb({w[i],w[u[i]]});
		}
	}
	sort(all(ranges));
	
	vector<pair<ll,ll>> tmpr;
	ll curs=-LINF,cure=-LINF;
	for(auto[l,r]:ranges){
		if(cure<l){
			if(cure!=-LINF)tmpr.pb({curs,cure});
			curs=l,cure=r;
		}
		else cure=max(cure,r);
	}
	tmpr.pb({curs,cure});
	swap(ranges,tmpr);
	
	if(ranges.size()==1){
		vector<int> res;
		for(int i=1;i<=n;++i)res.pb(i);
		sort(all(res),cmp);
		return res;
	}
	
	//pf("ranges: ");for(auto[a,b]:ranges)pf("(%lld %lld) ",a,b);pf("\n");
	
	vector<ll> pfxcost(sz(ranges),0);
	for(int i=0;i<sz(ranges);++i){
		if(i==0)continue;
		pfxcost[i]=pfxcost[i-1];
		pfxcost[i]+=ranges[i].fi-ranges[i-1].se;
		pfxcost[i]-=ranges[i].se-ranges[i].fi;
	}
	//pf("pfxcost: ");for(ll i:pfxcost)pf("%lld ",i);pf("\n");
	vector<ll> sfxcost(sz(ranges),0);
	for(int i=sz(ranges)-1;i>=0;--i){
		if(i==sz(ranges)-1)continue;
		sfxcost[i]=sfxcost[i+1];
		sfxcost[i]+=ranges[i+1].fi-ranges[i].se;
		sfxcost[i]-=ranges[i].se-ranges[i].fi;
	}
	//pf("sfxcost: ");for(ll i:sfxcost)pf("%lld ",i);pf("\n");
	vector<pair<ll,int>> pfxmncost;
	for(int i=0;i<sz(ranges);++i){
		if(i==0)pfxmncost.pb({0,0});
		else{
			pair<ll,int> cur=pfxmncost.back();
			cur=min(cur,{pfxcost[i],i});
			pfxmncost.pb(cur);
		}
	}
	ll mn=LINF;
	int a=-1,b=-1;
	for(int i=1;i<sz(ranges);++i){
		if(pfxmncost[i-1].fi+sfxcost[i]<mn){
			mn=pfxmncost[i-1].fi+sfxcost[i];
			a=pfxmncost[i-1].se;
			b=i;
		}
	}
	
	for(int i=0;i<sz(ranges);++i)stuff[i].clear();
	for(int i=1;i<=n;++i){
		int x=upper_bound(all(ranges),pair<ll,ll>(w[i],LINF))-ranges.begin()-1;
		stuff[x].pb(i);
	}
	
	vector<int> res;
	for(int i=0;i<=a;++i){//go down, then go up
		for(int x:stuff[i])res.pb(x);
	}
	sort(all(res),cmp);
	for(int i=a+1;i<b;++i){//go up, then go down
		sort(all(stuff[i]),cmp2);
		for(int x:stuff[i])res.pb(x);
	}
	vector<int> tmp;
	for(int i=b;i<sz(ranges);++i){//go up, then go down
		for(int x:stuff[i])tmp.pb(x);
	}
	sort(all(tmp),cmp2);
	for(int i:tmp)res.pb(i);
	
	return res;
}

ll calc(vector<int> &v){
	ll res=0;
	for(int i=1;i<n;++i){
		res+=abs(w[v[i]]-w[v[i-1]]);
	}
	return res;
}

int main(){
	sf("%d%d",&n,&m);
	for(int i=1;i<=n;++i)sf("%lld",&w[i]);
	for(int i=m+1;i<=n;++i)sf("%d",&u[i]);
	
	vector<int> v1=solve();
	//for(int i:v1)pf("%d ",i);pf("\n");
	ll ans1=calc(v1);
	for(int i=1;i<=n;++i)w[i]=-w[i];
	vector<int> v2=solve();
	//for(int i:v2)pf("%d ",i);pf("\n");
	ll ans2=calc(v2);
	
	if(ans1>ans2){
		swap(ans1,ans2);
		swap(v1,v2);
	}
	pf("%lld\n",ans1);
	for(int i:v1)pf("%d ",i);
	pf("\n");
}

/*
6 2
1 3 2 4 5 6
2 2 1 1
*/
