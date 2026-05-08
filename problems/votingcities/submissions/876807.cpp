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

const LL MAXN=5005;
vector<PLL> adj[MAXN];
LL dist[MAXN][33]; //msk of tickets used

struct cmp{
    bool operator()(pair<LL,PLL> a, pair<LL,PLL> b) {
		return a.A>b.A;
    }
};

void dij(vector<LL> v){
	priority_queue<pair<LL,PLL>, vector<pair<LL,PLL> >, cmp> pq;  
	for (LL s:v){
		dist[s][0]=0;
		pq.push(mp(0, mp(s,0)));
	}
	
	while (!pq.empty()){
		LL d=pq.top().A, u=pq.top().B.A, msk=pq.top().B.B;
		pq.pop();
		
		if (dist[u][msk]!=d) continue;
		for (PLL p:adj[u]){
			LL v=p.A, c=p.B;
			
			if (dist[v][msk]==-1 || dist[v][msk]>d+c){
				dist[v][msk]=d+c;
				pq.push(mp(dist[v][msk], mp(v,msk)));
			}
			
			FOR(i,5){
				if (msk&(1LL<<i)) continue;
				LL nmsk=(msk|(1LL<<i));
				LL nc=c*(10-(i+1))/10;
				
				if (dist[v][nmsk]==-1 || dist[v][nmsk]>d+nc){
					dist[v][nmsk]=d+nc;
					pq.push(mp(dist[v][nmsk], mp(v,nmsk)));
				}
			}
		}
	}
}

/*
3 2 1
2 
0 1 100
1 2 200
1
0 10 20 1000 2000 -1
*/

signed main(){
	FAST;
	LL n,e,k; cin>>n>>e>>k;
	vector<LL> v(k);
	FOR(i,k) cin>>v[i];
	while(e--){
		LL u,v,c; cin>>u>>v>>c;
		adj[v].push_back(mp(u,c));
	}
	memset(dist,-1,sizeof(dist));
	dij(v);
	
	LL q; cin>>q;
	while (q--){
		LL s; cin>>s;
		LL p[5];
		FOR(i,5) cin>>p[i];
		
		LL ans=1e18;
		FOR(msk,32){
			LL tmp=0;
			bool can=true;
			FOR(i,5){
				if (msk&(1LL<<i)){
					if (p[i]==-1) {can=false; break;}
					tmp+=p[i];
				}
			}
			
			if (!can || dist[s][msk]==-1) continue;
			ans=min(ans, dist[s][msk]+tmp);
		}
		if (ans==1e18) cout<<-1<<"\n";
		else cout<<ans<<"\n";
	}
	return 0;
}