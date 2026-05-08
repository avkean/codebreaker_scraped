#include <cassert>
#include <cstdio>
#include <cstdlib>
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

const LL MAXN=2e5+5;
struct Segment_Tree{
	LL st[4*MAXN];
	void init(){
		memset(st,0,sizeof(st));
	}
	void update(LL id, LL lf, LL rt, LL i, LL x){
		if (lf==rt){
			st[id]=x;
			return;
		}
		LL mid=(lf+rt)/2;
		if (i<=mid) update(id*2, lf, mid, i, x);
		else update(id*2+1, mid+1, rt, i, x);
		st[id]=min(st[id*2], st[id*2+1]);
	}
	
	LL get(LL id, LL lf, LL rt, LL l, LL r){
		if (l>rt || r<lf) return MAXN;
		if (l<=lf && rt<=r) return st[id];
		LL mid=(lf+rt)/2;
		return min(get(id*2, lf, mid, l, r), get(id*2+1, mid+1, rt, l, r));
	}
	
	LL walk(LL id, LL lf, LL rt, LL x){
		if (st[id]>x) return -1;
		if (lf==rt) return lf;
		LL mid=(lf+rt)/2;
		if (st[id*2+1]<=x) return walk(id*2+1, mid+1, rt, x);
		else return walk(id*2, lf, mid, x);
	}
};

vector<LL> c[MAXN];
LL nxt[MAXN], d[MAXN];

signed main(){
	FAST;
	LL n,m,q; cin>>n>>m>>q;
	FR(i,1,n+1){
		LL b; cin>>b;
		c[b].push_back(i);
	}
	FOR(i,m){
		if (c[i].empty()) continue;
		
		FOR(j,SZ(c[i])-1){
			nxt[c[i][j]]=c[i][j+1];
			d[c[i][j]]=c[i][j+1]-c[i][j];
		}
		nxt[c[i].back()]=n+1;
		d[c[i].back()]=n+1;
	}
	
	Segment_Tree s1, s2;
	s1.init();
	s2.init();
	FR(i,1,n+1){
		s1.update(1,1,n,i,nxt[i]);
		s2.update(1,1,n,i,d[i]);
	}
	
	while (q--){
		LL l,r; cin>>l>>r;
		l++;
		r++;
		LL idx=s1.walk(1,1,n,r);
		if (idx<l){
			cout<<-1<<"\n";
			continue;
		}
		cout<<s2.get(1,1,n,l,idx)<<"\n";
	}
	return 0;
}
