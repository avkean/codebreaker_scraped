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
#define SZ(x) int(x.size())
#define FR(i,a,b) for(int i=(a);i<(b);++i)
#define FOR(i,n) FR(i,0,n)
#define FAST ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define A first
#define B second
#define mp(a,b) make_pair(a,b)
typedef int LL;
typedef long double LD;
typedef unsigned long long ULL;
typedef unsigned __int128 U128;
typedef __int128 I128;
typedef std::pair<int,int> PII;
typedef std::pair<LL,LL> PLL;
using namespace std;

//first find k: min #of jars needed
//k jars with sum(b_i,k)>=sum(a_i, n), sum(a_i, k) as big as possible
//so if we fix sum(a_i, k), what is maximum b_i sum we can get?
//sum[a_i][k] max b_i sum
//solve n<=100

//dp[i][j][s] -> until index i weve taken j items, b_i sum is s, store max sum of a_i 
//dp[i][j][s]=max(dp[i-1][j][s], dp[i-1][j-1][s-b[i]]+a[i])
//return max(dp[n][k][s])
//time complexity = 100*100*10000 trust

//dp[i][s] = #take, max a_sum
//dp[i][s] = dp[i-1][s], dp[i-1][s-b[i]] is valid, we preserve min j

const LL MAXN=1003;
LL dp[MAXN][MAXN*100+2][2]; //j, sum_a
LL a[MAXN], b[MAXN];

signed main(){
	FAST;
	LL n; cin>>n;
	LL sum=0, sumb=0;
	
	FR(i,1,n+1){
		cin>>a[i];
		sum+=a[i];
	}
	FR(i,1,n+1){
		cin>>b[i];
		sumb+=b[i];
	}
	
	FOR(i,n+1) FOR(s,sumb+1) dp[i][s][0]=dp[i][s][1]=-1;
	FOR(i,n+1) dp[i][0][0]=dp[i][0][1]=0;
	
	FR(i,1,n+1) FR(s,1,sumb+1){
		dp[i][s][0]=dp[i-1][s][0];
		dp[i][s][1]=dp[i-1][s][1];
		
		if (s<b[i]) continue;
		LL p=dp[i-1][s-b[i]][0]; 
		
		if (p==-1) continue;
		if (p+1<dp[i][s][0] || dp[i][s][0]==-1){
			dp[i][s][0]=p+1;
			dp[i][s][1]=dp[i-1][s-b[i]][1]+a[i];
		}
		else if (p+1==dp[i][s][0]) dp[i][s][1]=max(dp[i][s][1], dp[i-1][s-b[i]][1]+a[i]);
	}
	LL k=n, ans=sum;
	FR(s,sum,sumb+1){
		LL t1=dp[n][s][0], t2=dp[n][s][1];

		if (t1==-1) continue;
		if (t1<k){
			k=t1;
			ans=sum-t2;
		}
		else if (t1==k) ans=min(ans,sum-t2);
	}
	cout<<k<<" "<<ans;
	return 0;
}