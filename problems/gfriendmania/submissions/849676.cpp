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

const LL MAXN=6e5+5;
struct segment_tree{
	LL st[4*MAXN];
	void build(){
		memset(st,0,sizeof(st));
	}
	LL get(LL id, LL left, LL right, LL x, LL y){
		if (left>y || right<x) return 0;
		if (x<=left && right<=y ) return st[id];
		LL mid=(left+right)/2;
		return (get(id*2,left,mid,x,y)+get(id*2+1,mid+1,right,x,y));
	}
	void update(LL id, LL left, LL right, LL pos, LL x){
		if (pos<left || pos>right) return;
		if (left==right){
			st[id]+=x;
			return;
		}
		LL mid=(left+right)/2;
		update(id*2, left, mid, pos, x);
		update(id*2+1, mid+1, right, pos, x);
		st[id]=st[id*2]+st[id*2+1];	
	}
};

LL q[MAXN][3], p[MAXN];
signed main(){
	FAST;
	LL n,z; cin>>n>>z;
	vector<LL> order;
	
	FR(i,1,n+1){
		cin>>p[i];
		order.push_back(p[i]);
	}
	
	FOR(i,z){
		char c; cin>>c;
		if (c=='!'){
			LL k,x; cin>>k>>x;
			q[i][0]=1;
			q[i][1]=k;
			q[i][2]=x;
			order.push_back(x);
		}
		else{
			LL a,b; cin>>a>>b;
			q[i][0]=2;
			q[i][1]=a;
			q[i][2]=b;
			order.push_back(a);
			order.push_back(b);
		}
	}
	
	sort(order.begin(),order.end());
	auto it=unique(order.begin(),order.end());
	order.erase(it,order.end());
	LL sz=SZ(order);
	
	segment_tree seg;
	FR(i,1,n+1){
		p[i]=lower_bound(order.begin(),order.end(),p[i])-order.begin()+1;
		seg.update(1,1,sz,p[i],1);
	}
	FOR(i,z){
		LL t=q[i][0];
		if (t==1){
			LL k=q[i][1], x=q[i][2];
			x=lower_bound(order.begin(),order.end(),x)-order.begin()+1;
			seg.update(1,1,sz,x,1);
			seg.update(1,1,sz,p[k],-1);
			p[k]=x;
		}
		else{
			LL a=q[i][1], b=q[i][2];
			a=lower_bound(order.begin(),order.end(),a)-order.begin()+1;
			b=lower_bound(order.begin(),order.end(),b)-order.begin()+1;
			LL ta=seg.get(1,1,sz,a,sz);
			LL tb=seg.get(1,1,sz,1,b);
			cout<<max(0LL,ta+tb-n)<<"\n";
		}
	}
	return 0;
}