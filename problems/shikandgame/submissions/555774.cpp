#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define MAXN (1000005)
int main(){
	ios_base::sync_with_stdio(false);cin.tie(0);
	ll N,E,T;
	cin>>N>>E>>T;
	ll X[N + 1];
	for(ll i = 1;i <= N;i++){
		cin>>X[i];
	}
	X[0] = 0; //dummy position, actually can set X[0] to any value (i.e. -1e18) doesn't matter we won't use X[0] at all anyways
	ll dp[N + 1];
	for(ll i = 0;i <= N;i++){
		dp[i] = 1e18;
	}
	dp[0] = 0;
	ll ptr = 0; //the rightmost index where (X[i] - X[j]) > T
	ll minimum = 1e18;
	for(ll i = 1;i <= N;i++){
		while(ptr < i && 2 * (X[i] - X[ptr + 1]) > T){
			minimum = min(minimum,dp[ptr] - (2 * X[ptr + 1]));
			ptr++;
		}
		dp[i] = min(dp[i],dp[ptr] + T); //Case 1: T > (X[i] - X[j]) [we can prove that dp[ptr] will be the best transition among [ptr,i - 1] because the dp table itself is monotonically increasing (i.e. dp[i] <= dp[i + 1])]
		dp[i] = min(dp[i],minimum + (2 * X[i])); //Case 2: T <= (X[i] - X[j]) [we already used the variable "minimum" to keep track of the best index to transition from so far in the range of [0,ptr - 1] where we use 1-indexed, pos 0 is just a dummy position for convenience]
	}
	cout<<E + dp[N]<<'\n';
}