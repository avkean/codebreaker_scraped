//what in the edi
//hopefully I understood the proof correctly🤡

#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 1e6+5;

ll N,a[maxn];
vector<ll> wat[maxn];
ll dp[maxn][30][2];
int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N;
    for(int i=1;i<=N;i++) cin >> a[i];
    for(ll i=1;i<=N;i++){
        for(ll j=max(i-4,1ll);j<=min(i+4,N);j++){
            wat[i].push_back(a[j]-1);
            wat[i].push_back(a[j]);
            wat[i].push_back(a[j]+1);
        }
    }
    for(int j=0;j<wat[1].size();j++){
        dp[1][j][0] = llabs(wat[1][j]-a[1]);
        dp[1][j][1] = llabs(wat[1][j]-a[1]);
    }

    for(int i=2;i<=N;i++){
        for(int j=0;j<wat[i].size();j++) dp[i][j][0] = dp[i][j][1] = LLONG_MAX;

        for(int j=0;j<wat[i].size();j++){
            ll cst = llabs(wat[i][j]-a[i]);
            for(int j2=0;j2<wat[i-1].size();j2++){
                if(wat[i-1][j2]<wat[i][j]){
                    if(dp[i-1][j2][1]!=LLONG_MAX) dp[i][j][0] = min(dp[i][j][0],dp[i-1][j2][1]+cst);
                }
                else if(wat[i-1][j2]>wat[i][j]){
                    if(dp[i-1][j2][0]!=LLONG_MAX) dp[i][j][1] = min(dp[i][j][1],dp[i-1][j2][0]+cst);
                }
                else{
                   if(dp[i-1][j2][0]!=LLONG_MAX) dp[i][j][0] = min(dp[i][j][0],dp[i-1][j2][0]+cst);
                   if(dp[i-1][j2][1]!=LLONG_MAX) dp[i][j][1] = min(dp[i][j][1],dp[i-1][j2][1]+cst); 
                }
            }
        }
    }


    ll ans = LLONG_MAX;
    for(int j=0;j<wat[N].size();j++){
        ans = min(ans,dp[N][j][0]);
        ans = min(ans,dp[N][j][1]);
    }
    cout << ans << '\n';
}
