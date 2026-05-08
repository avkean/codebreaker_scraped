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

#define maxn 100005
#define bsz 800

int n,w,q,x[maxn],ans[maxn];
int mn[20][maxn],mx[20][maxn];
vector<ii> qrys;
int nx[maxn];//end of next range in this bucket
int num[maxn];//number of jumps inside the bucket
int far[maxn];//end of last range in this bucket
priority_queue<ii> merge_size;//we merge when the size is >= this

inline int msb(int x){ return 32-__builtin_clz(x); }
inline int qmn(int l,int r){
	int k=msb(r-l+1)-1;
	return min(mn[k][l],mn[k][r-(1<<k)+1]);
}
inline int qmx(int l,int r){
	int k=msb(r-l+1)-1;
	return max(mx[k][l],mx[k][r-(1<<k)+1]);
}

void rebuild(int cur,int k){
	int bid=cur/bsz;
	int l=bid*bsz,r=min(n-1,l+bsz-1);
	nx[cur]=r;//can go out of this bucket
	int pl=x[cur],pr=x[cur]+w-1,pv=cur;
	for(int i=cur;i<=r;++i){
		int l=x[i],r=x[i]+w-1;
		if(min(pr,r)-max(pl,l)+1<k){
			merge_size.push({min(pr,r)-max(pl,l)+1,cur});
			nx[cur]=i-1;
			break;
		}
		pl=max(pl,l);
		pr=min(pr,r);
	}
	for(int i=r;i>=l;--i){
		if(nx[i]>=r)num[i]=0,far[i]=i-1;
		else{
			num[i]=num[nx[i]+1]+1;
			far[i]=far[nx[i]+1];
		}
	}
}

int main(){
	sf("%d%d%d",&n,&w,&q);
	for(int i=0;i<n;++i){
		sf("%d",&x[i]);
		mn[0][i]=mx[0][i]=x[i];
	}
	for(int k=1;k<20;++k){
		for(int i=0;i+(1<<k)<=n;++i){
			mn[k][i]=min(mn[k-1][i],mn[k-1][i+(1<<(k-1))]);
			mx[k][i]=max(mx[k-1][i],mx[k-1][i+(1<<(k-1))]);
		}
	}
	
	for(int i=0;i<q;++i){
		int k;sf("%d",&k);
		qrys.pb({k,i});
	}
	sort(all(qrys),greater<ii>());
	
	//initalize buckets
	for(int bid=0;bid<=n/bsz;++bid){
		int l=bid*bsz,r=min(n-1,l+bsz-1);
		for(int i=l;i<=r;++i){
			rebuild(i,w+1);
		}
	}
	
	for(auto[k,id]:qrys){
		while(!merge_size.empty()&&merge_size.top().fi>=k){
			rebuild(merge_size.top().se,k);
			merge_size.pop();
		}
		int cur=0;
		while(true){
			ans[id]+=num[cur];
			cur=far[cur];
			int lo=cur+1,hi=n-1,res=INF;
			while(lo<=hi){
				int mid=(lo+hi)>>1;
				int mxl=qmx(cur+1,mid),mnr=qmn(cur+1,mid)+w-1;
				if(mnr-mxl+1>=k)res=mid,lo=mid+1;
				else hi=mid-1;
			}
			if(res+1<n)++ans[id];
			cur=res+1;
			if(cur>=n)break;
		}
	}
	
	for(int i=0;i<q;++i)pf("%d\n",ans[i]);
}
