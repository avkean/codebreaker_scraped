#include <algorithm>
#include <cmath>
#include <cstring>
#include <iostream>
#include <iomanip>
#include <limits.h>
#include <set>
#include <string>
#include <queue>
#include <stack>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <deque>
#include <map>
#include <chrono>
#include <random>
#include <bitset>
#include <tuple>
#define SZ(x) int(x.size())
#define FR(i,a,b) for(int i=(a);i<(b);++i)
#define FOR(i,n) FR(i,0,n)
#define FAST ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define A first
#define B second
#define mp(a,b) make_pair(a,b)
typedef long long LL;
typedef long double LD;
typedef unsigned long long ULL;
typedef unsigned __int128 U128;
typedef __int128 I128;
typedef std::pair<int,int> PII;
typedef std::pair<LL,LL> PLL;
using namespace std;

const LL MAXN=1e6+6;
struct node{
	LL pref, suf, mx, sum;
};

struct segment_tree{
	node st[4*MAXN];
	node base;	
	void init(){
		base.pref=-1e18;
		base.suf=-1e18;
		base.mx=-1e18;
		base.sum=-1e18;
	}
	
	node merge(node a, node b){
		node ans;
		ans.pref=max(a.pref, a.sum+b.pref);
		ans.suf=max(b.suf,b.sum+a.suf);
		ans.mx=max(a.mx,max(b.mx, a.suf+b.pref));
		ans.sum=a.sum+b.sum;
		return ans;
	}
	
	void update(LL id, LL lf, LL rt, LL i, LL x){
		if (i<lf || rt<i) return;
		if (lf==rt){
			st[id].pref=x;
			st[id].suf=x;
			st[id].mx=x;
			st[id].sum=x;
			return;
		}
		LL mid=(lf+rt)/2;
		if (i<=mid) update(id*2,lf,mid,i,x);
		else update(id*2+1,mid+1,rt,i,x);
		st[id]=merge(st[id*2],st[id*2+1]);
	}
	
	node get(LL id, LL lf, LL rt, LL l, LL r){
		if (l>rt || r<lf) return base;
		if (l<=lf && rt<=r) return st[id];
		LL mid=(lf+rt)/2;
		return merge(get(id*2,lf,mid,l,r), get(id*2+1,mid+1,rt,l,r));
	}
};

signed main(){
	FAST;
	LL n; cin>>n;
	segment_tree seg;
	seg.init();
	FR(i,1,n+1){
		LL x; cin>>x;
		seg.update(1,1,n,i,x);
	}
	LL m; cin>>m;
	
	cout<<max(seg.get(1,1,n,1,n).mx,0LL)<<"\n";
	while(m--){
		LL i,x; cin>>i>>x;
		i++;
		seg.update(1,1,n,i,x);
		//FR(i,1,n+1) cout<<seg.get(1,1,n,i,i).mx<<" ";
		//cout<<"\n";
		cout<<max(seg.get(1,1,n,1,n).mx,0LL)<<"\n";
	}
	return 0;
}