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
#define SZ(x) int(x.size())
#define FR(i,a,b) for(int i=(a);i<(b);++i)
#define FOR(i,n) FR(i,0,n)
#define FAST ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define A first
#define B second
typedef long long LL;
typedef long double LD;
typedef std::pair<int,int> PII;
typedef std::pair<LL,LL> PLL;
using namespace std;
 
const LL MAXN=2e5+5;
const LL MOD=998244353;
LL st[4*MAXN], la[4*MAXN];
LL pref[MAXN];
 
void updatenode(LL id, LL left, LL right, LL v){
	st[id]=(((pref[left]-pref[right+1]+MOD)%MOD)*v)%MOD;
	la[id]=v;
}
 
void push(LL id, LL left, LL right){
	if (left==right || la[id]==-1) return;
	LL mid=(left+right)/2;
	updatenode(id*2, left, mid, la[id]);
	updatenode(id*2+1, mid+1, right, la[id]);
	la[id]=-1;
}
 
void update(LL id, LL left, LL right, LL l, LL r, LL v){
	if (left>r || right<l) return;
	if (left>=l && right<=r){
		updatenode(id, left, right, v);
		return;
	}
	
	push(id, left, right);
	LL mid=(left+right)/2;
	update(id*2, left, mid, l, r, v);
	update(id*2+1, mid+1, right, l, r, v);
	st[id]=(st[id*2]+st[id*2+1])%MOD;
}
 
LL get(LL id, LL left, LL right, LL x, LL y){
	if (x>right || y<left) return 0;
	if (x<=left && y>=right) return st[id];
	
	push(id, left, right);
	LL mid=(left+right)/2;
	return (get(id*2, left, mid, x, y)+get(id*2+1, mid+1, right, x, y))%MOD;
}

signed main(){
	FAST;
	LL n,q; cin>>n>>q;
	pref[n]=1;
	for (int i=n-1; i>=1; i--) pref[i]=(1+(pref[i+1]*10)%MOD)%MOD;
	
	memset(la,-1,sizeof(la));
	update(1,1,n,1,n,1);
	while(q--){
		LL l,r,d; cin>>l>>r>>d;
		update(1,1,n,l,r,d);
		cout<<get(1,1,n,1,n)<<"\n";
	}
	return 0;
}