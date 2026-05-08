
#include <bits/stdc++.h>

using namespace std;
#define ll long long
typedef pair<ll,ll> ii;
const ll bignum=1e17;
const int inf= 2e9;
const int mod= 1e9+7;
ll dp[3005][3005];
int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    string a,b;
    cin>>a>>b;
    for (int i=0;i<3005;i++){
        for (int j=0;j<3005;j++){
            dp[i][j]=inf;
			if (j == 0) dp[i][j] = i;
			if (i == 0) dp[i][j] = j;
        }
    }
    dp[0][0]=0;
    for (int i=0;i<a.size();i++){
        for (int j=0;j<b.size();j++){
            if (b[j]!=a[i])
            dp[i+1][j+1]=min({dp[i][j],dp[i][j+1],dp[i+1][j]})+1;
            else{
                dp[i+1][j+1]=dp[i][j];
            }
        }
    }
    cout<<dp[a.size()][b.size()];
    return 0;
}
