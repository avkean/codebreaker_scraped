#include<bits/stdc++.h>
using namespace std;
#define ll long long

ll n, k, a[405], prefix[405], ans = 1e18, mx1;
vector<vector<ll> > dp(405, vector<ll> (405, 1e18));

int main(){
    cin.tie(0)->sync_with_stdio(0);
    cin>>n>>k;
    for(int i=1;i<=n;i++) cin>>a[i];
    prefix[1] = a[1];
    for(int i=2;i<=n;i++) prefix[i] += prefix[i-1] + a[i];
    for(int i=0;i<=n;i++){
        if(i==0) dp[i][0] = 0;
        mx1 = max(mx1, a[i]);
        dp[i][0] = (mx1*i)-prefix[i];
    } 
    for(int i=2;i<=n;i++){
        for(int m=1;m<=k;m++){
            ll mx = 0;
            for(int j=i;j>0;j--){
                mx = max(mx, a[j]);
                ll w = mx*(i-j+1)-(prefix[i]-prefix[j-1]);
                dp[i][m] = min(dp[i][m], dp[j-1][m-1]+w);
            }
        }
    }
    for(int m=0;m<=k;m++){
        ans = min(ans, dp[n][m]);
    }
    cout<<ans;
}