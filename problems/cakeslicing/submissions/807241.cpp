//orz pannawit supanwassa my one and only goat


#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
typedef long double ld;
const ll maxn = 2505;
ll N,M,a[maxn];
ld dp[maxn][maxn];
int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> M;
    for(int i=1;i<=N;i++) cin >> a[i];
    sort(a+1,a+N+1,greater<ll>());
	//greedy proof (idk wat they yapping about) 
	//https://www.luogu.com.cn/article/m9zpxjw5
    for(int i=1;i<=N;i++){
        dp[i][0] = dp[i-1][0]+a[i];
        for(int j=1;j<=M;j++){
            ld dif = (-dp[i-1][j]+dp[i-1][j-1]+a[i])/ld(2.0);
            dif = min(ld(a[i]), dif);
            dp[i][j] = min(dp[i-1][j]+dif,dp[i-1][j-1]+a[i]-dif);
        }
    }
    cout << fixed << setprecision(10) << dp[N][M] << '\n';
}