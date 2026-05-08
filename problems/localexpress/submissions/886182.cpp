#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
	int N,K;
    cin>>N>>K;
    int mod = 1000000007;
    long long dp[N], end[N];
    dp[0] = 0;
    dp[1] = 1;
    for(int i = 0; i<K-2;i++){
        end[i] = 0;
    }
    end[K-2] = 1;
    end[K-1] = 0;
    for(int i = 2; i<K; i++){
        dp[i] = dp[i-1]*2;
        dp[i] %= mod;
    }
    for(int i = K; i<N; i++){
        end[i] = dp[i-K+1];
        end[i] %= mod;
        while(dp[i-1]*2-end[i-2]<=0){
            dp[i-1] += mod;
        }
        dp[i] = dp[i-1]*2-end[i-2];
        dp[i-1] %= mod;
        dp[i] %= mod;
    }
    
    //cout<<dp[40]<<" "<<end[39]<<"\n";
    //cout<<dp[40]*2-end[39]<<"\n";
    int ans = 0;
    for(int i = 0; i<N; i++){
        //dp[i] %= mod;
        //cout<<i<<" "<<dp[i]<<" "<<end[i]<<"\n";
    }
    for(int i = 2; i<=K; i++){
        //cout<<dp[N-i]<<"+";
        ans += dp[N-i];
        ans%=mod;
    }
    cout<<ans;
}
