#include <bits/stdc++.h>
using namespace std;

int main() {
	int N;
    int mod = 1e9+7;
    cin>>N;
    int dp[N+1], sum[N+1];
    //sum[i]= sum(dp[i] from i to N)
    dp[N] = 1;
    sum[N] = 1;
    for(int i = N-1; N/2+1<=i; i--){
        dp[i] = 0;
        sum[i] = 1;
        //cout<<i<<" "<<dp[i]<<"\n";
    }
    for(int i = N/2; 0<i; i--){
        dp[i] = sum[2*i];
        sum[i] = sum[i+1]+dp[i];
        sum[i] %= mod;
        //cout<<i<<" "<<dp[i]<<"\n";
    }
    cout<<sum[1];
}

