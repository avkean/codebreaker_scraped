#include <cstdio>
#include <cstdlib>
#include <vector>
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
#include <deque>
#include <map>
#include <chrono>
#include <random>
#include <bitset>
#include <tuple>
#include <cassert>
#define SZ(x) (LL)(x.size())
#define FR(i,a,b) for(LL i=(a);i<(b);++i)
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
typedef std::pair<LD,LD> PLD;
using namespace std;

const LL MAXN=1e5+5;
LL d[MAXN], c[MAXN];
LL ans[MAXN];

signed main(){
	FAST;
	LL n; cin>>n;
	FR(i,1,n+1) cin>>d[i];
	
	LL cur=0;
	FR(i,1,n+1){
		cin>>c[i];
		cur+=c[i];
	}
	cur+=2*d[n];
	
	ans[n]=cur;
	priority_queue<PLL,vector<PLL>,greater<PLL> > pq;
	FR(i,1,n+1) pq.push(mp(c[i],i));
	
	set<LL> used;
	FOR(i,n+1) used.insert(i);
	
	LL idx=n;
	for (int i=n-1; i>=1; i--){
		while (!pq.empty() && pq.top().B>=idx) pq.pop();
		LL d1=pq.top().A, id=pq.top().B;
		
		auto it=used.lower_bound(idx);
		it--;
		LL pre=*it;
		//cout<<"pre: "<<pre<<"\n";
		
		LL d2=2*(d[idx]-d[pre])+c[idx];
		if (d2>d1){
			ans[i]=ans[i+1]-d1;
			used.erase(id);
			pq.pop();
		}
		else{
			ans[i]=ans[i+1]-d2;
			used.erase(idx);
			idx=pre;
		}
		//for (LL x:used) cout<<x<<" ";
		//cout<<"\n";
	}
	FR(i,1,n+1) cout<<ans[i]<<"\n";
	return 0;
}