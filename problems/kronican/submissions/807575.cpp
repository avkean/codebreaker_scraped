#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <bits/stdc++.h>
using namespace std;
typedef int ll;
const ll maxn = 20;

ll N,K;
ll c[maxn][maxn];

ll dp[1ll<<maxn];
inline void dfs(ll mask){
    if(dp[mask]!=-1) return;
    ll num = __builtin_popcountll(mask);
    if(num==K){
        dp[mask] = 0;
        return;
    }

    dp[mask] = INT_MAX;
    for(int i=0;i<N;i++) for(int j=0;j<N;j++) if(i!=j){
        if((mask&(1ll<<i)) && (mask&(1ll<<j))){
            dfs(mask^(1ll<<i));
            dp[mask] = min(dp[mask],dp[mask^(1ll<<i)]+c[i][j]);
        }
    }
}

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> K;
    for(int i=0;i<N;i++) for(int j=0;j<N;j++) cin >> c[i][j];
    ll mask = 0;
    for(int i=0;i<N;i++) mask |= (1ll<<i);
    memset(dp,-1,sizeof(dp));
    dfs(mask);
    cout << dp[mask] << '\n';
}