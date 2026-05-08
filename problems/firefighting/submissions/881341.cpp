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

//for each: store deepest in its subtree that hasnt been fire stationed?
//mistake: u need to track nearest fire station for each vertex
const LL MAXN=3e5+5;
vector<PLL> adj[MAXN];
LL far[MAXN], opt[MAXN];
LL n,k; 
vector<LL> ans;

void dfs(LL u, LL par, LL dist){
	opt[u]=1e18;
	for (PLL pp:adj[u]){
		LL v=pp.A, w=pp.B;
		if (v==par) continue;
		dfs(v,u,w);
		
		far[u]=max(far[u], far[v]+w);
		opt[u]=min(opt[u], opt[v]+w);
	}
	if (far[u]+opt[u]<=k) far[u]=-1e18;
	if (far[u]+dist>k){
		ans.push_back(u);
		opt[u]=0;
		far[u]=-1e18;
	}
}


signed main(){
	FAST;
	cin>>n>>k;
	FOR(i,n-1){
		LL a,b,c; cin>>a>>b>>c;
		adj[a].push_back(mp(b,c));
		adj[b].push_back(mp(a,c));
	}
	dfs(1,-1,1e18);
	
	cout<<SZ(ans)<<"\n";
	for (LL x:ans) cout<<x<<" ";
	return 0;
}