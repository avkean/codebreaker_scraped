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

const LL MAXN=2e5+5;
struct node{
	LL lmin, l, rmin, r;
};

struct segment_tree{
	node st[4*MAXN];
	node base;
	node get1(LL id, LL left, LL right, LL x, LL y){ //get left
		if (left>y || right<x) return base;
		if (x<=left && right<=y ) return st[id];
		LL mid=(left+right)/2;
		
		node t1=get1(id*2,left,mid,x,y), t2=get1(id*2+1, mid+1, right, x, y);
		if (t1.lmin-t1.l<t2.lmin-t2.l) return t1;
		else return t2;
	}
	node get2(LL id, LL left, LL right, LL x, LL y){ //get left
		if (left>y || right<x) return base;
		if (x<=left && right<=y ) return st[id];
		LL mid=(left+right)/2;
		
		node t1=get2(id*2,left,mid,x,y), t2=get2(id*2+1, mid+1, right, x, y);
		if (t1.rmin+t1.r<t2.rmin+t2.r) return t1;
		else return t2;
	}
	void update(LL id, LL left, LL right, LL pos, LL x){
		if (pos<left || pos>right) return;
		if (left==right){
			st[id].lmin=x;
			st[id].l=pos;
			st[id].rmin=x;
			st[id].r=pos;
			return;
		}
		
		LL mid=(left+right)/2;
		update(id*2, left, mid, pos, x);
		update(id*2+1, mid+1, right, pos, x);
		
		node t1=st[id*2], t2=st[id*2+1];
		if (t1.lmin-t1.l<t2.lmin-t2.l){
			st[id].lmin=t1.lmin;
			st[id].l=t1.l;
		}
		else{
			st[id].lmin=t2.lmin;
			st[id].l=t2.l;
		}
		if (t1.rmin+t1.r<t2.rmin+t2.r){
			st[id].rmin=t1.rmin;
			st[id].r=t1.r;
		}
		else{
			st[id].rmin=t2.rmin;
			st[id].r=t2.r;
		}
	}
};

signed main(){
	FAST;
	LL n,q; cin>>n>>q;
	segment_tree seg;
	seg.base.lmin=1e18;
	seg.base.rmin=1e18;
	seg.base.l=0;
	seg.base.r=0;
	
	FR(i,1,n+1){
		LL p; cin>>p;
		seg.update(1,1,n,i,p);
	}
	while(q--){
		LL t; cin>>t;
		if (t==1){
			LL k,x; cin>>k>>x;
			seg.update(1,1,n,k,x);
		}
		else{
			LL k; cin>>k;
			node t1=seg.get1(1,1,n,1,k), t2=seg.get2(1,1,n,k,n);
			LL d1=t1.lmin+k-t1.l, d2=t2.rmin+t2.r-k;
			cout<<min(d1,d2)<<"\n";
		}
	}
	return 0;
}