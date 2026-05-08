//orz LCJLY

#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxm = 505;
const ll maxn = 5005;

ll N,M,a[maxm];
ll dp[maxm][maxn][2];
ll solve(){
    cin >> N >> M;
    for(int i=1;i<=M;i++) cin >> a[i];
    for(int i=1;i<=M;i++) a[i] %= N;
    memset(dp,-1,sizeof(dp));
    dp[0][0][0] = dp[0][0][1] = 0;
    for(int i=1;i<=M;i++){
        for(int j=0;j<N;j++) for(int b=0;b<2;b++){
            ll curt = (b ? 0:a[i]);
            if(b && j!=a[i]) continue; 
            dp[i][j][b] = LLONG_MAX;
            //no pass 12
            if(dp[i-1][j][0]!=-1){
                dp[i][j][b] = min(dp[i][j][b],dp[i-1][j][0]+llabs(curt-a[i-1]));
            }
            if(dp[i-1][j][1]!=-1) dp[i][j][b] = min(dp[i][j][b],dp[i-1][j][1]+curt);
            //clockwise pass 12
            if(dp[i-1][(j-1+N)%N][0]!=-1 && curt<a[i-1]){
                dp[i][j][b] = min(dp[i][j][b],dp[i-1][(j-1+N)%N][0]+curt+N-a[i-1]);
            }
            //anticlockwise pass 12
            if(dp[i-1][(j+1)%N][0]!=-1 && a[i-1]<curt){
                dp[i][j][b] = min(dp[i][j][b],dp[i-1][(j+1)%N][0]+a[i-1]+N-curt);
            }
            if(dp[i-1][(j+1)%N][1]!=-1 && curt!=0){
                dp[i][j][b] = min(dp[i][j][b],dp[i-1][(j+1)%N][1]+N-curt);
            }
            if(dp[i][j][b]==LLONG_MAX) dp[i][j][b] = -1;
        }
    }
    ll ans = LLONG_MAX;
    for(int j=0;j<N;j++) for(int b=0;b<2;b++) if(dp[M][j][b]!=-1) ans = min(dp[M][j][b],ans);
    return ans;
}

int main() {
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    ll t;cin >> t;
    ll ans = 0;
    for(int i=1;i<=t;i++){
        ans += solve()*i;
    }
    cout << ans << '\n';
}