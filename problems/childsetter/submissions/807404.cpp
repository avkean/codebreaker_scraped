#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 55;
const ll MOD = 1e9+7;

ll N;
ll L[maxn],R[maxn];

ll dp[55][55][4005];
ll prel[4005],prer[4005];


int main(){
    memset(dp,-1,sizeof(dp));
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N;
    for(int i=0;i<N;i++) cin >> L[i] >> R[i];

    for(int l=N;l>=0;l--) for(int r=N-l;r>=0;r--){
        prel[0] = dp[l+1][r][0];
        for(int diff=1;diff<=4000;diff++){
            prel[diff] = prel[diff-1]+dp[l+1][r][diff];
            prel[diff] %= MOD;
        }
        prer[0] = dp[l][r+1][0];
        for(int diff=1;diff<=4000;diff++){
            prer[diff] = prer[diff-1]+dp[l][r+1][diff];
            prer[diff] %= MOD;
        }
        for(int diff=-2000;diff<=2000;diff++){
        if(l+r==N){
            dp[l][r][diff+2000] = 1;
            continue;
        }
        if(l+r>N) continue;
        dp[l][r][diff+2000] = 0;
        if(diff>=0){
            dp[l][r][diff+2000] += prel[diff-L[l]+2000];
            dp[l][r][diff+2000] %= MOD;
            dp[l][r][diff+2000] += MOD-(diff-R[l]+2000-1<0 ? 0:prel[diff-R[l]+2000-1]);
            dp[l][r][diff+2000] %= MOD;
            if(diff-R[l]<=0 && 0<=diff-L[l]){
                dp[l][r][diff+2000] += MOD-dp[l+1][r][2000];
                dp[l][r][diff+2000] %= MOD;
            }
        }
        else if(diff<0){
            dp[l][r][diff+2000] += prer[diff+R[N-r-1]+2000];
            dp[l][r][diff+2000] %= MOD;
            dp[l][r][diff+2000] += MOD-(diff+L[N-r-1]+2000-1<0 ? 0:prer[diff+L[N-r-1]+2000-1]);
            dp[l][r][diff+2000] %= MOD;
            if(diff+L[N-r-1]<=0 && 0<=diff+R[N-r-1]){
                dp[l][r][diff+2000] += MOD-dp[l][r+1][2000];
                dp[l][r][diff+2000] %= MOD;
            }
        }
        }
    }
    cout << dp[0][0][2000] << '\n';
}