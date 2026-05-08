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
vector<pair<LL,PLL> > adj[MAXN];
LL dist[MAXN][3];
//consider the transition guy

void dij(LL x, int t){
	priority_queue<PLL, vector<PLL>, greater<PLL> > pq;
	dist[x][t]=0;
	pq.push(mp(0,x));
	
	while (!pq.empty()){
		LL d=pq.top().A, u=pq.top().B;
		pq.pop();
		if (d!=dist[u][t]) continue;
		
		for (pair<LL,PLL> pp:adj[u]){
			LL v=pp.A, w=pp.B.A;
			if (t==1) w+=pp.B.B;
			if (dist[v][t]==-1 || d+w<dist[v][t]){
				dist[v][t]=d+w;
				pq.push(mp(dist[v][t],v));
			}
		}
	}
}

signed main(){
	FAST;
	LL n,m,a,b,c; cin>>n>>m>>a>>b>>c;
	while (m--){
		LL u,v,f,s; cin>>u>>v>>f>>s;
		adj[u].push_back(mp(v,mp(f,s)));
		adj[v].push_back(mp(u,mp(f,s)));
	}
	
	memset(dist,-1,sizeof(dist));
	dij(a,0);
	dij(b,1);
	dij(c,2);
	
	LL ans=1e18;
	FR(i,1,n+1) ans=min(ans, dist[i][0]+dist[i][1]+dist[i][2]);
	cout<<ans;
	return 0;
}