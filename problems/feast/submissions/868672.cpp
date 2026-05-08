#include<bits/stdc++.h>
using namespace std;
 
typedef long long ll;

#define fi first
#define se second
#define pii pair<int,int>
#define pll pair<long long,long long>
#define pb push_back
#define debug(x) cerr<<#x<<"="<<x<<endl
#define inf 1ll<<60
#define rep(i,a,b) for (ll i=a;i<(b);i++)
#define MP make_pair
#define mod (ll)998244353
#define SZ(x) (int(x.size()))
#define ALL(x) x.begin(),x.end()
#define endl "\n" 
ll lowbit(ll x) {return x&(-x);}

const ll maxn = 3e5+5;
ll n,k;
ll a[maxn];
pll dp[maxn][2]; 

pll wqs(ll lambda){
	dp[1][0]=MP(0ll,0ll);
	dp[1][1]=MP(a[1]-lambda,1ll);
	rep(i,2,n+1){
		dp[i][0]=max(dp[i-1][0], dp[i-1][1]);
		dp[i][1]=MP(dp[i-1][0].fi+a[i]-lambda, dp[i-1][0].se+1);
		dp[i][1]=max(dp[i][1], MP(dp[i-1][1].fi+a[i], dp[i-1][1].se));
	}
	return max(dp[n][0],dp[n][1]);
}

signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>n>>k;
	rep(i,1,n+1)cin>>a[i];
	ll lo = 0, hi = inf;
	while(lo<hi){
		ll mid = (lo+hi+1)/2;
		if(wqs(mid).se>=k)lo=mid;
		else hi=mid-1;
	}
	cout<< wqs(lo).fi + k*lo <<endl;
	return 0;
}

/*
dp[i][0/1] stores max penalised sum up to index i given i is in an old or new subarray
f(x) = max sum available using x subarrays
g(x) = max penalised subarray sum using x subarrays = f(x) - 入x (入 is the cost of creating a subarray)
f(x) is concave, g(x) also concave as a result
consider graph of f(x)
Suppose a line with gradient 入 passes through (x,f(x)):
eqn of that line is f(x) = 入x + v => v = f(x) - 入x = g(x)
Thus finding g(x) <=> finding max y intercept of line with slope 入 that is in contact with f(x)
Since f(x) is concave, max g(x) is when x=x* and the line is just touching (x*,f(x*))
Our dp will always find the max g(x*) and return (g(x*),x*) for a given 入

But we want f(K) as the answer
Note 1: 
Because the problem allows at most K subarrays, if the unpenalized maximum sum naturally uses < K subarrays, the binary search will settle on 入 = 0
The final answer is simply the maximum sum with 0 penalty.

Notice that as 入 increases x* decreases since creating subarrays costs more and vice versa
By changing 入 we can tune x* until x* = K, and obtain f(K)
if x* >= K, 入 is small enough to allow >=K subarrays, record 入 as a potential answer and increase 入 to see if we get closer to K
if x* < K, 入 is too large, restricting us to < K subarrays, decrease 入
In the graph with f(x), this means we just keep changing the slope of the line with gradient 入 until the binary search range is exhausted. 
With the y-intercept g(x*) returned by our DP, we can extrapolate to get f(K) = g(x*) + 入K

Note 2:
When multiple x values have the same g(x), return the largest x as x*
This is because we are asking if x* >= K for a given 入
Suppose f(x) is a stright line for x in [l,r], K is between [l,r] and 入 is the slope of the line 

if tiebreak with r:
r >= k, so binary search goes:
入 is high enough to potentially be our answer, check if can go higher

if tiebreak with l:
l < k, so binary search goes:
入 resulted in too few subarrays, need to decrease 入, abandons the correct 入, jumps over the flat collinear segment

Binary search ends with largest penalty 入 that satisfies x* >= K.
this 入 is guaranteed to be the slope of the segment containing K

Even if x* > K, they are on the same line so the extrapolation to get f(K) will be fine as g(x*) and 入 is the same
*/
