#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 1005;

ll N,X,l[maxn],w[maxn],t[maxn];
ll dp[maxn][maxn];

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> X;
    for(int i=1;i<=N;i++) cin >> l[i] >> w[i] >> t[i];


    dp[0][0] = 0;
    for(int i=1;i<=N;i++){
        for(int j=0;j<=X;j++){
            dp[i][j] = dp[i-1][j]+l[i];
            if(j-t[i]>=0) dp[i][j] = max(dp[i][j],dp[i-1][j-t[i]]+w[i]);        
        }
        for(int j=1;j<=X;j++) dp[i][j] = max(dp[i][j],dp[i][j-1]);
    }
    cout << dp[N][X] << '\n';
}