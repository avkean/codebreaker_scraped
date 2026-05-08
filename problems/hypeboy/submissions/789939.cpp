#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 205;
const ll maxb = 60;

ll N,M,a[maxn],pre[maxn];
bool b[61];

ll dp[maxn][maxn][61][2];
bool visited[maxn][maxn][61][2];
ll dfs(ll l,ll r,ll lay,bool bound){
    if(lay<0){
        if(l==r) return 0;
        else return LLONG_MIN;
    }
    if(visited[l][r][lay][bound]) return dp[l][r][lay][bound];
    visited[l][r][lay][bound] = true;
    dp[l][r][lay][bound] = dfs(l,r,lay-1,bound && !b[lay]);

    if(!bound || b[lay]){
        ll dpl = dfs(l,r,lay-1,bound);
        if(dpl!=LLONG_MIN){
            dp[l][r][lay][bound] = max(dp[l][r][lay][bound],
            dpl+pre[r]-pre[l-1]);
        }
    }
    if(!bound || b[lay]) for(int m=l;m<r;m++){
        ll dpl = dfs(l,m,lay-1,bound && !b[lay]);
        ll dpr = dfs(m+1,r,lay-1,bound);
        if(dpl==LLONG_MIN || dpr==LLONG_MIN) continue;
        dp[l][r][lay][bound] = max(dp[l][r][lay][bound],
        dpl+dpr+pre[r]-pre[m]);
    }
    return dp[l][r][lay][bound];
}


int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> M;
    for(int i=1;i<=N;i++) cin >> a[i];

    for(int i=1;i<=N;i++) pre[i] = a[i]+pre[i-1];
    for(int i=0;i<61;i++) b[i] = ((M&(1ll<<i))!=0);
    cout << dfs(1,N,60,true) << '\n';
}