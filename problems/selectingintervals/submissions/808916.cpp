//trivial dp question
//I still need edi somehow ToT
//am I washed???

#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 1505;

ll N,S,M,K,a[maxn];
ll rl[maxn];


ll pre[maxn];
ll dp[maxn][maxn];
bool can(ll x){
    pre[0] = 0;
    for(int i=1;i<=N;i++) pre[i] = pre[i-1]+(a[i]<=x);

    for(int i=0;i<=M;i++) dp[0][i] = 0;
    for(int i=1;i<=N;i++) for(int j=0;j<=M;j++){
        dp[i][j] = dp[i-1][j];
        if(j>0 && rl[i]!=LLONG_MAX) dp[i][j] = max(dp[i][j],dp[rl[i]-1][j-1]+pre[i]-pre[rl[i]-1]);
    }
    return dp[N][M]>=K;
}

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> S >> M >> K;
    for(int i=1;i<=N;i++) cin >> a[i];
    fill(rl,rl+N+1,LLONG_MAX);
    for(int i=0;i<S;i++){
        ll l,r;cin >> l >> r;
        rl[r] = min(rl[r],l);
    }
    for(int i=N-1;i>=0;i--) rl[i] = min(rl[i],rl[i+1]);

    ll l=0,r=1e9+5;
    while(r-l>1){
        ll mid = l+r>>1;
        if(can(mid)) r = mid;
        else l = mid;
    }
    if(!can(r)) cout << "-1\n";
    else cout << r << '\n';
	return 0;
}