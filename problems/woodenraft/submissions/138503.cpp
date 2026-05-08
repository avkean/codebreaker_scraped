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

#define maxn 500005
#define int long long

int n,a[maxn],pfx[maxn],mx;
int sm,cnt[maxn];

bool check(int x,int y){
	//case 1: from separate things
	int num=n-(lower_bound(a,a+n,x)-a);
	if(num>=2){
		int good=0;
		for(int i=x/y*y;i<=mx;i+=y){
			int l=i+x%y,r=min(i+y-1,mx);
			if(l>mx)continue;
			if(l!=0)good+=pfx[r]-pfx[l-1];
			else good+=pfx[r];
		}
		good=min(good,2ll);//won't "cut off" more than needed
		int bad=2-good;//removes one extra segment
		int segs=cnt[y]-good*(x/y)-bad*((x+y-1)/y);
		if(segs>=x){
			return true;
		}
	}
	//case 2: from same thing
	num=n-(lower_bound(a,a+n,2*x)-a);
	if(num>=1){
		int good=0;
		for(int i=(2*x)/y*y;i<=mx;i+=y){
			int l=i+(2*x)%y,r=min(i+y-1,mx);
			if(l>mx)continue;
			if(l!=0)good+=pfx[r]-pfx[l-1];
			else good+=pfx[r];
		}
		good=min(good,1ll);
		int bad=1-good;
		int segs=cnt[y]-good*(2*x/y)-bad*((2*x+y-1)/y);
		if(segs>=x){
			return true;
		}
	}
	return false;
}

main(){
	sf("%d",&n);
	for(int i=0;i<n;++i){
		sf("%d",&a[i]);
		sm+=a[i];
		mx=max(mx,a[i]);
		++pfx[a[i]];
	}
	sort(a,a+n);
	for(int i=2;i<=mx;++i){
		pfx[i]+=pfx[i-1];
	}
	int ans=0;
	for(int y=2;y<=mx;++y){
		for(int l=0;l<=mx;l+=y){
			int r=min(l+y-1,mx);
			if(l!=0)cnt[y]+=(pfx[r]-pfx[l-1])*(l/y);
			else cnt[y]+=pfx[r]*(l/y);
		}
		int lo=2,hi=sm/y,mid,res=0;
		while(lo<=hi){
			mid=(lo+hi)>>1;
			if(check(mid,y))res=mid,lo=mid+1;
			else hi=mid-1;
		}
		ans=max(ans,res*y);
	}
	pf("%lld\n",ans);
}
