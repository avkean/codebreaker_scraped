#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 105;
const ll maxk = 105;

ll N,K,M;
ll dp[maxn][maxn*maxn*maxk];
ll pre[maxk];

int main() {
    cin >> N >> K >> M;
    dp[0][0] = 1;
    for(int i=1;i<=N;i++){
        fill(pre,pre+K,0);
        for(int j=0;j<=N*N*K;j++){
            ll tmp = j%i;
            pre[tmp] += dp[i-1][j];
            pre[tmp] %= M;
            if(j-(K+1)*i>=0){
                pre[tmp] -= dp[i-1][j-(K+1)*i];
                pre[tmp] = (pre[tmp]+M)%M;
            }
            dp[i][j] = pre[tmp];
            
        }
    }
    for(int a=1;a<=N;a++){
        ll ans = 0;
        for(int s=0;s<=a*a*K;s++){
            ans += (dp[a-1][s]*dp[N-a][s])%M;
            ans %= M;
        }
        ans *= (K+1)%M;
        ans %= M;
        --ans;
        cout << ans << '\n';
    }
}
