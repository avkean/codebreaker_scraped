#include <bits/stdc++.h>
using namespace std;
const long long mod=998244353;
int n,k;
long long c,dp[2][10000005];
int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> n >> k >> c;
	k=min(n,k);
	for(int i=1; i<=k; i++) dp[1][i]=c;
	long long wind1=0,wind2=0;
	for(int i=1; i<=n; i++){
		dp[0][i]+=(c-2ll)*wind1%mod;
		if(dp[0][i]>=mod) dp[0][i]-=mod;
		dp[0][i]+=(c-1ll)*wind2%mod;
		if(dp[0][i]>=mod) dp[0][i]-=mod;
		dp[1][i]+=wind1;
		if(dp[1][i]>=mod) dp[1][i]-=mod;
		wind1+=dp[0][i];
		if(wind1>=mod) wind1-=mod;
		wind2+=dp[1][i];;
		if(wind2>=mod) wind2-=mod;
		if(i>k){
			wind1-=dp[0][i-k];
			if(wind1<0) wind1+=mod;
			wind2-=dp[1][i-k];
			if(wind2<0) wind2+=mod;
		}
		//cout << dp[0][i] << ' ' << dp[1][i] << '\n';
	}
	long long ans=dp[0][n];
	//if(n==k) ans+=c;
	if(ans>=mod) ans-=mod;
	for(long long i=2; i<=k; i++){
		ans+=(i-1ll)*(c-1ll)%mod*dp[1][n-i]%mod;
		if(ans>=mod) ans-=mod;
		ans+=(i-1ll)*(c-2ll)%mod*dp[0][n-i]%mod;
		if(ans>=mod) ans-=mod;
	}
	cout << ans;
}
