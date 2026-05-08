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
LL dp[MAXN][MAXN]; //node i, j in subtree chosen
vector<PLL> adj[MAXN];
LL sz[MAXN];
LL n;

void dfs(LL u, LL par){
    dp[u][1]=0;
    sz[u]=1;

    for (PLL p: adj[u]){
        if (p.A==par) continue;
        LL v=p.A;
        dfs(v,u);

        LL tmp[MAXN];
        FR(i,1,n+1) tmp[i]=(LL)1e18;
        
        FR(i,1,sz[u]+1){
			if (dp[u][i]==(LL)1e18) continue;
            FR(j,1,sz[v]+1){
				if (dp[v][j]==(LL)1e18) continue;
                tmp[i+j]=min(tmp[i+j], dp[u][i]+dp[v][j]+p.B);
            }
		}
		FR(i,1,sz[u]+sz[v]+1) dp[u][i]=min(dp[u][i], tmp[i]);
        sz[u]+=sz[v];
    }
}

signed main(){
	FAST;
	cin>>n;
	FOR(i,n-1){
		LL a,b,t; cin>>a>>b>>t;
		adj[a].push_back(mp(b,t));
		adj[b].push_back(mp(a,t));
	}
	
	FR(i,1,n+1) FR(j,2,n+1) dp[i][j]=(LL)1e18;
	//each node merge upwards -> O(n) time? so hopefully n^2
	dfs(1,-1);
	FR(i,2,n+1) cout<<2*dp[1][i]<<" ";
	return 0;
}
