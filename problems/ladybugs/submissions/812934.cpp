#include <bits/stdc++.h>
using namespace std;
#define int long long
const int INF=1e17;
int n;

signed main(){
    ios_base::sync_with_stdio(0);cin.tie(0);
    cin>>n;

    vector<int> a(n);
    for(int i=0;i<n;i++) cin>>a[i];

    vector<int> dp(n,1); 
    int ans=0;
    for(int i=0;i<n;i++){
        for(int j=i-1;j>=0;j--){
            if((a[i] & a[j])==0){
                dp[i]=max(dp[i], dp[j]+1);
            }
        }
        ans=max(ans,dp[i]);
    }

    cout<<ans;
}