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

const LL MAXN=2e4+4;
LL a[MAXN], col[MAXN], dp[MAXN];
bool rem[MAXN];

LL cse;
//if col[a[u]]==1 || a[u]==0
LL dfs(LL u){
	if (u==-1) return 0;
	if (dp[u]!=-1) return dp[u];
	col[u]=1;
	LL ans;
	
	if (cse==1){
		if (rem[u] || (a[u]!=-1 && col[a[u]]==1) || a[u]==0) ans=-1e18;
		else ans=1+dfs(a[u]); 
	}
	else{
		if (rem[u]) ans=0;
		else if ((a[u]!=-1 && col[a[u]]==1) || a[u]==0) ans=-1e18;
		else ans=1+dfs(a[u]);
	}
	
	dp[u]=ans;
	col[u]=2;
 	return ans;
}

LL dfs2(){
	LL u=0;
	LL len=0;
	while (u!=-1){
		len++;
		rem[u]=true;
		u=a[u];
		if (u==0 || rem[u]) {cse=1; break;}
		else if (u==-1) {cse=2; break;}
	}
	return len;
	
}

/*
10
2 5 4 4 -1 1 -1 6 0 8
*/

signed main(){
	FAST;
	LL n; cin>>n;
	FOR(i,n) cin>>a[i];
	FOR(i,MAXN) rem[i]=false;
	LL len=dfs2();
	memset(dp,-1,sizeof(dp));
	
	LL temp=0;
	FR(i,1,n) {
		if (dp[i]==-1) temp=max(temp, dfs(i));
		//cout<<i<<": "<<dp[i]<<"\n";
	}
	cout<<temp+len;
	return 0;
}
