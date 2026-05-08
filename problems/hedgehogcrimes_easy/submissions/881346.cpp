#include <bits/stdc++.h>
using namespace std;

int main() {
	int N,K;
    cin>>N>>K;
    int mod = 998244353;
    int dp[N][K];
    for(int j = 0; j<K; j++){
        dp[0][j] = 0;
    }
    for(int i = 0; i<N; i++){
        for(int j = 0; j<K; j++){
            dp[i][j] = 0;
        }
    }
    dp[0][0] = 1;
    dp[0][1] = 1;
    dp[1][0] = 2;
    for(int i = 1; i<N; i++){
        for(int j = 1; j<K; j++){
            dp[i][j] = dp[i-1][j-1];
            dp[i+1][0] += dp[i][j];
            dp[i+1][0]%= mod;
        }
        dp[i+1][0]+=dp[i][0];
        dp[i+1][0] %= mod;
    }
    int ans = 0;
    for(int i = 0; i<K; i++){
        ans+= dp[N-1][i];
        ans %= mod;
    }
    cout<<ans;
}
