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
#define mp(a,b) make_pair(a,b)
typedef long long LL;
typedef long double LD;
typedef std::pair<int,int> PII;
typedef std::pair<LL,LL> PLL;
using namespace std;

/*
4 5 
1 2 2
2 4 2
1 3 10
3 4 7 
1 4 7
*/ 

const LL MAXN=1e5+5;
vector<LL> c[MAXN], adj[MAXN]; //vector of costs, rev adjacency
LL dist[MAXN];

LL dijkstra(LL n){
	priority_queue<PLL, vector<PLL>, greater<PLL> > pq;
	memset(dist,-1,sizeof(dist));
	pq.push(mp(0,n));
	dist[n]=0;
	while(!pq.empty()){
		LL d=pq.top().A, u=pq.top().B;
		pq.pop();
		if (d!=dist[u]) continue;
		for (LL v:adj[u]){
			LL w=c[v].back();
			c[v].pop_back();
			if (dist[v]==-1 || d+w<dist[v]){
				dist[v]=d+w;
				pq.push(mp(dist[v],v));
			}
		}
	}
	return dist[1];
}

signed main(){
	FAST;
	LL n,m; cin>>n>>m;
	FOR(i,m){
		LL a,b,C; cin>>a>>b>>C;
		adj[b].push_back(a);
		c[a].push_back(C);
	}
	FR(i,1,n+1) sort(c[i].begin(),c[i].end());
	cout<<dijkstra(n);
	return 0;
}